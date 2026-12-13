/**
 * @file war.cpp
 * @brief Play the War card game against the computer!
 * @author Justin Thoreson
 * @date Fall 2026
 *
 * Compiled with the following flags:
 * - GCC: 
 *     -std=c++23
 *     -Wall -Werror -Wextra -Wpedantic
 *     -Wshadow -Wconversion -Wsign-conversion -Wnull-dereference
 *     -O3 (for release)
 * - MSVC:
 *     /std:c++latest
 *     /Wall /WX /EHsc
 *     /O2 (for release)
 *     /wd4710 - Function marked inline was not inlined (/O2 only)
 *     /wd4711 - Function was marked inline automatically (/O2 only)
 *     /wd5045 - Compiler may insert a Spectre mitigation
 *
 * The game can run to completion without any input from the player. However,
 * in the event that a player wishes to manually draw a card, they can do so by
 * pressing the ENTER key after compiling the program with the PLAYER_INPUT
 * preprocessor macro defined.
 *
 * For GCC, add the -DPLAYER_INPUT flag. For MSVC, add /D PLAYER_INPUT.
 *
 * A good way to test that hitting the ENTER key works is to execute the command
 * "yes '' | ./a.out", which operates in a similar way to running the non-input
 * version of the game.
 */

#include "card.hpp"
#include "deck.hpp"
#include "hand.hpp"
#include "pile.hpp"
#include <cassert>
#include <cstdint>
#include <print>
#include <random>
#include <tuple> // std::ignore
#ifdef PLAYER_INPUT
#include <cstdio>
#include <iostream>
#include <string>
#endif

namespace {

/**
 * @brief The total number of players/hands.
 */
constexpr std::uint8_t kNumPlayers = 2u;

/**
 * @brief The maximum number of rounds permitted.
 *
 * This value is determined after numerous trials of manual testing.
 *
 * There are two main outcomes: either a player collects all 52 cards in the
 * deck, or the round limit is reached, and the player with the most cards wins
 * (or, if both players have the same number of cards, they tie). My intent is
 * to balance the two scenarios such that neither one is overly frequent.
 *
 * Furthermore, it is often that a game of War can exceed hundreds, even
 * thousands, of rounds. It is even possible for the cards to be played in such
 * an order that the game continues infinitely. As to have a deterministic
 * outcome, and as to not bore the player with an unending game, a round limit
 * is applied. This limit keeps the game long enough to be interesting without
 * going far overboard.
 */
constexpr std::uint16_t kMaxRounds = 300u;

/**
 * @brief The maximum number of cards to face down during a war scenario.
 */
constexpr std::uint8_t kMaxFaceDownCardCount = 3u;

/**
 * @brief Deal out cards to both players.
 * @param[in,out] deck The deck of cards to deal from.
 * @param[in,out] playerHand The player's hand of cards to deal to.
 * @param[in,out] cpuHand The computer's hand of cards to deal to.
 */
void DealCards(Deck& deck, Hand& playerHand, Hand& cpuHand);

/**
 * @brief Draw a card from the provided hand and add it to the draw pile.
 * @param[in,out] drawPile The pile in which drawn cards are added to.
 * @param[in,out] hand The hand to draw a card from.
 * @return The card drawn from the hand.
 */
[[nodiscard]] Card DrawCard(Pile& drawPile, Hand& hand);

/**
 * @brief Display cards that have been drawn.
 * @param[in] playerCard The player's drawn card.
 * @param[in] cpuCard The computer's drawn card.
 */
void DisplayDrawnCards(const Card playerCard, const Card cpuCard);

/**
 * @brief Award the cards in the draw pile to the given hand (war/round winner).
 * @param[in,out] drawPile The played/discarded cards up for grabs.
 * @param[in,out] hand The winner's hand.
 */
void AwardDrawPile(Pile& drawPile, Hand& hand);

#ifdef PLAYER_INPUT
/**
 * @brief Block and continue only when the player presses "ENTER".
 */
void AwaitUserInput();
#endif

/**
 * @brief Play a single round of war.
 * @param[in,out] playerHand The player's hand of cards.
 * @param[in,out] cpuHand The computer's hand of cards.
 */
void PlayRound(Hand& playerHand, Hand& cpuHand);

/**
 * @brief Play through a war scenario.
 * @param[in,out] drawPile The discarded cards up for grabs during a war event.
 * @param[in,out] playerHand The player's hand of cards.
 * @param[in,out] cpuHand The computer's hand of cards.
 */
void ResolveWar(Pile& drawPile, Hand& playerHand, Hand& cpuHand);

/**
 * @brief Checks if a player has won.
 * @param[in] playerHand The player's hand of cards.
 * @param[in] cpuHand The computer's hand of cards.
 * @return True if there is a winner, false otherwise.
 */
[[nodiscard]] bool IsWinner(
    const Hand& playerHand, const Hand& cpuHand) noexcept;

/**
 * @brief Display final results of the game.
 * @param[in] playerHand The player's hand of cards.
 * @param[in] cpuHand The computer's hand of cards.
 */
void DisplayResults(const Hand& playerHand, const Hand& cpuHand);

/**
 * @brief Conduct the game of War.
 */
void PlayWarGame();

} // anonymous namespace

int main() {
    PlayWarGame();
    return 0;
}

namespace {

void DealCards(Deck& deck, Hand& playerHand, Hand& cpuHand) {
    assert(deck.GetCardCount() && deck.GetCardCount() % kNumPlayers == 0u);
    for (std::uint8_t i = 0u; i < kStandardDeckSize; i += kNumPlayers) {
        playerHand.AddCardToTop(deck.PopTop());
        cpuHand.AddCardToTop(deck.PopTop());
    }
}

[[nodiscard]] Card DrawCard(Pile& drawPile, Hand& hand) {
    assert(hand.GetCardCount());
    Card card = hand.PopTop();
    drawPile.AddCardToTop(card);
    return card;    
}

void DisplayDrawnCards(const Card playerCard, const Card cpuCard) {
    std::print("You drew {} ", Card::RankAsName(playerCard.GetRank()));
    std::print("of {}. ", Card::SuitAsName(playerCard.GetSuit()));
    std::print("Computer drew {} ", Card::RankAsName(cpuCard.GetRank()));
    std::print("of {}. ", Card::SuitAsName(cpuCard.GetSuit()));
}

void AwardDrawPile(Pile& drawPile, Hand& hand) {
    const std::uint8_t drawPileCardCount = drawPile.GetCardCount();
    for (std::uint8_t i = 0u; i < drawPileCardCount; i++) {
        hand.AddCardToBottom(drawPile.PopTop());
    }
}

#ifdef PLAYER_INPUT
void AwaitUserInput() {
    bool can_continue = false;
    while (!can_continue) {
        std::print("Press ENTER to continue. ");
        std::string input;
        if(std::getline(std::cin, input)) {
            if (input.empty()) {
                can_continue = true;
            } else {
                std::print("Some other text was entered. ");
            }
        } else if (std::cin.eof() || std::cin.fail()) {
            std::print("\nAn error occurred processing input. ");
            std::clearerr(stdin);
            std::cin.clear();
        }
    }    
}
#endif

void PlayRound(Hand& playerHand, Hand& cpuHand) {
    assert(playerHand.GetCardCount() && cpuHand.GetCardCount());

#ifdef PLAYER_INPUT
    // Await user input before continuing.
    std::print("Ready to draw? ");
    AwaitUserInput();
    std::println();
#endif
    
    // Draw top card and add it to the pile
    Pile drawPile;
    Card playerCard = DrawCard(drawPile, playerHand);
    Card cpuCard = DrawCard(drawPile, cpuHand);
    DisplayDrawnCards(playerCard, cpuCard);

    // Compare cards; invoke a war if cards have matching ranks
    if (playerCard > cpuCard) {
        std::println("You win the round!");
        AwardDrawPile(drawPile, playerHand);
    } else if (playerCard < cpuCard) {
        std::println("Computer wins the round.");
        AwardDrawPile(drawPile, cpuHand);
    } else if (playerCard == cpuCard) {
        std::println("WAR!");
        ResolveWar(drawPile, playerHand, cpuHand);
    }
#ifdef PLAYER_INPUT
    std::println();
#endif
}

void ResolveWar(Pile& drawPile, Hand& playerHand, Hand& cpuHand) {
    // If a player has run out of cards and cannot complete the war, then add
    // any remaining cards in play (draw pile) to the winner's hand.
    if (playerHand.IsEmpty()) {
        AwardDrawPile(drawPile, cpuHand);
        return;
    }
    if (cpuHand.IsEmpty()) {
        AwardDrawPile(drawPile, playerHand);
        return;
    }

#ifdef PLAYER_INPUT
    // Await user input before continuing.
    std::print("Ready to play your war cards? ");
    AwaitUserInput();
    std::println();
#endif

    // Draw cards "face down". Card counts are non-zero at this stage.
    const std::size_t playerFaceDownCardCount = std::min(
        static_cast<std::uint8_t>(playerHand.GetCardCount() - 1u),
        kMaxFaceDownCardCount);
    const std::size_t cpuFaceDownCardCount = std::min(
        static_cast<std::uint8_t>(cpuHand.GetCardCount() - 1u),
        kMaxFaceDownCardCount);
    for (std::size_t i = 0u; i < playerFaceDownCardCount; i++) {
        std::ignore = DrawCard(drawPile, playerHand);
    }
    for (std::size_t i = 0u; i < cpuFaceDownCardCount; i++) {
        std::ignore = DrawCard(drawPile, cpuHand);
    }
    assert(playerHand.GetCardCount() && cpuHand.GetCardCount());
    std::print("War cards played. ");

#ifdef PLAYER_INPUT
    // Await user input before continuing.
    std::print("Ready to draw? ");
    AwaitUserInput();
    std::println();
#endif

    // Draw next card "face up"
    Card playerCard = DrawCard(drawPile, playerHand);
    Card cpuCard = DrawCard(drawPile, cpuHand);
    DisplayDrawnCards(playerCard, cpuCard);

    // Compare cards; conduct another war if necessary.
    if (playerCard > cpuCard) {
        std::println("You win the war!");
        AwardDrawPile(drawPile, playerHand);
    } else if (playerCard < cpuCard) {
        std::println("Computer wins the war.");
        AwardDrawPile(drawPile, cpuHand);
    } else {
        std::println("WAR!");
        ResolveWar(drawPile, playerHand, cpuHand);
    }
}

[[nodiscard]] bool IsWinner(
    const Hand& playerHand, const Hand& cpuHand
) noexcept {
    return !playerHand.GetCardCount() || !cpuHand.GetCardCount();
}

void DisplayResults(const Hand& playerHand, const Hand& cpuHand) {
    const std::size_t playerCardCount = playerHand.GetCardCount();
    const std::size_t cpuCardCount = cpuHand.GetCardCount();
    std::println("\nGame complete. Final results:");
    std::println("Your cards: {}", playerCardCount);
    std::println("Computer cards: {}", cpuCardCount);
    if (playerCardCount > cpuCardCount) {
        std::println("You win!");
    } else if (playerCardCount < cpuCardCount) {
        std::println("Computer wins.");
    } else {
        std::println("You and the computer have tied!");
    }
}

void PlayWarGame() {
    Deck deck;
    thread_local std::mt19937 randEngine(std::random_device{}());
    deck.Shuffle(randEngine);
    Hand playerHand;
    Hand cpuHand;
    DealCards(deck, playerHand, cpuHand);
    std::println("Deck shuffled. {} cards dealt to each. Let's play!\n",
                 kStandardDeckSize / kNumPlayers);
    std::uint16_t currentRound = 1u;
    while (currentRound <= kMaxRounds && !IsWinner(playerHand, cpuHand)) {
        std::print("Round {}. ", currentRound);
        PlayRound(playerHand, cpuHand);
        currentRound++;
    }
    DisplayResults(playerHand, cpuHand);
}

} // anonymous namespace

