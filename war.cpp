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



#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <print>
#include <random>
#include <ranges>
#include <string>
#include <tuple> // std::ignore
#include <vector>
#ifdef PLAYER_INPUT
#include <cstdio>
#include <iostream>
#endif



namespace {

//------------------------------------------------------------------------------
// Playing card with suit and rank

/**
 * @brief An abstraction of a playing card.
 */
class Card {
public:

    /**
     * @brief The ranks of a playing card deck in new deck order (NDO)
     */
    enum class Rank : std::uint8_t {
      Ace = 1u,
      Two, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
      Jack, Queen, King,

      Min = Ace, Max = King
    };
    
    /**
     * @brief The suits of a playing card deck in new deck order (NDO).
     */
    enum class Suit : std::uint8_t {
      Spades, Diamonds, Clubs, Hearts,

      Min = Spades, Max = Hearts
    };

    /**
     * @brief Convert a value to a card rank.
     * @param[in] value The integer value.
     * @return The card rank.
     */
    [[nodiscard]] static constexpr Rank ValueAsRank(
        const std::uint8_t value) noexcept;

    /**
     * @brief Convert a value to a card suit.
     * @param[in] value The integer value.
     * @return The card suit.
     */
    [[nodiscard]] static constexpr Suit ValueAsSuit(
        const std::uint8_t value) noexcept;
    
    /**
     * @brief Convert a card rank into an underlying integer value.
     * @param[in] rank A card rank.
     * @return The corresponding value of the card suit.
     */
    [[nodiscard]] static constexpr std::uint8_t RankAsValue(
        const Rank rank) noexcept;
    
    /**
     * @brief Convert a card suit into an underlying integer value.
     * @param[in] suit A card suit.
     * @return The corresponding value of the card suit.
     */
    [[nodiscard]] static constexpr std::uint8_t SuitAsValue(
        const Suit suit) noexcept;
    
    /**
     * @brief Convert a card rank into a string name.
     * @param[in] rank A card rank.
     * @return The corresponding name of the rank.
     */
    [[nodiscard]] static std::string RankAsName(const Rank rank);

    /**
     * @brief Convert a card suit into a string name.
     * @param[in] suit A card suit.
     * @return The corresponding name of the suit.
     */
    [[nodiscard]] static std::string SuitAsName(const Suit suit);

private:

    /**
     * @brief The rank of the card.
     */
    Rank m_Rank{Rank::Min};

    /**
     * @brief The suit of the card.
     */
    Suit m_Suit{Suit::Min};

public:

    /**
     * @brief Construct a Card object.
     */
    constexpr Card() noexcept = default;

    /**
     * @brief Construct a Card object from a Rank and a Suit.
     * @param[in] rank The rank of the card.
     * @param[in] suit The suit the card belongs to.
     */
    constexpr Card(const Rank rank, const Suit suit) noexcept;
    
    /**
     * @brief Retrieve the rank of the card.
     * @return The rank of the card.
     */
    [[nodiscard]] constexpr Rank GetRank() const noexcept;

    /**
     * @brief Retrieve the suit of the card.
     * @return The suit of the card.
     */
    [[nodiscard]] constexpr Suit GetSuit() const noexcept;
    
    /**
     * @brief Retrieve the value of the card.
     * 
     * War assumes Ace high.
     *
     * @return The integer value of the card.
     */
    [[nodiscard]] constexpr std::uint8_t GetValue() const noexcept;

    /**
     * @brief Determine if the card is equal to another card.
     * @param[in] other Another card.
     * @return True if the cards are equal, false otherwise.
     */
    [[nodiscard]] constexpr bool operator==(const Card& other) const noexcept;

    /**
     * @brief Determine if the card is greater than another card.
     * @param[in] other Another card.
     * @return True if the card is greater than the other card, false otherwise.
     */
    [[nodiscard]] constexpr bool operator>(const Card& other) const noexcept;

    /**
     * @brief Determine if the card is less than another card.
     * @param[in] other Another card.
     * @return True if the card is less than the other card, false otherwise.
     */
    [[nodiscard]] constexpr bool operator<(const Card& other) const noexcept;
};



//------------------------------------------------------------------------------
// Deck of cards

/**
 * @brief The number of cards in a standard playing card deck.
 */
constexpr size_t kStandardDeckSize = 52;

/**
 * @brief A deck of cards.
 *
 * Drawing/looking at a card in an empty deck is an error.
 * Callers are responsible for calling IsEmpty() first.
 */
class Deck {
private:

    /**
     * @brief The cards within the deck.
     */
    std::vector<Card> m_Cards;

public:

    /**
     * @brief Construct a Deck object.
     */
    Deck();
    
    /**
     * @brief Shuffle the deck.
     * @tparam RandEngine The type of random number generator engine to use.
     * @param[in] engine The random number generator engine used to shuffle.
     */
    template <typename RandEngine>
    void Shuffle(RandEngine& engine);
    
    /**
     * @brief Retrieve the number of cards within the deck.
     * @return The number of cards.
     */
    [[maybe_unused]] [[nodiscard]]
    constexpr std::uint8_t GetCardCount() const noexcept;
    
    /**
     * @brief Determine if the deck is empty or not.
     * @return True if the deck has no cards, false otherwise.
     */
    [[maybe_unused]] [[nodiscard]] constexpr bool IsEmpty() const noexcept;
    
    /**
     * @brief Retrieve the top card in the deck.
     * @return The top card.
     */
    [[nodiscard]] constexpr Card GetTop() const noexcept;
    
    /**
     * @brief Retrieve the bottom card in the deck.
     * @return The bottom card.
     */
    [[nodiscard]] constexpr Card GetBottom() const noexcept;
    
    /**
     * @brief Remove the top card from the deck.
     *
     * Cards are typically taken from the top of the deck, so the deck is stored
     * so that the end of the vector is considered the top for best performance.
     *
     * @return The top card.
     */
    [[nodiscard]] constexpr Card PopTop() noexcept;
    
    /**
     * @brief Remove the bottom card from the deck.
     * @return The bottom card.
     */
    [[maybe_unused]] [[nodiscard]] constexpr Card PopBottom() noexcept;

};



//------------------------------------------------------------------------------
// Hand of cards

/**
 * @brief A playing hand of cards.
 */
class Hand {
private:

    /**
     * @brief The cards within the hand.
     */
    std::vector<Card> m_Cards;

public:

    /**
     * @brief Construct a Hand object.
     */
    constexpr Hand() noexcept = default;
    
    /**
     * @brief Retrieve the number of cards within the hand.
     * @return The number of cards.
     */
    [[nodiscard]] constexpr std::uint8_t GetCardCount() const noexcept;
    
    /**
     * @brief Determine if the hand is empty or not.
     * @return True if the hand has no cards, false otherwise.
     */
    [[nodiscard]] constexpr bool IsEmpty() const noexcept;
    
    /**
     * @brief Add a card to the top of the hand.
     * @param[in] card The new card to add.
     */
    constexpr void AddCardToTop(const Card card);
    
    /**
     * @brief Add a card to the bottom of the hand.
     * @param[in] card The new card to add.
     */
    constexpr void AddCardToBottom(const Card card);

    /**
     * @brief Retrieve the top card in the hand.
     * @return The top card.
     */
    [[nodiscard]] constexpr Card GetTop() const noexcept;
    
    /**
     * @brief Retrieve the bottom card in the hand.
     * @return The bottom card.
     */
    [[nodiscard]] constexpr Card GetBottom() const noexcept;
    
    /**
     * @brief Remove the top card from the hand.
     * @return The top card.
     */
    [[nodiscard]] constexpr Card PopTop() noexcept;
    
    /**
     * @brief Remove the bottom card from the hand.
     * @return The bottom card.
     */
    [[nodiscard]] constexpr Card PopBottom() noexcept;
};



//------------------------------------------------------------------------------
// Pile

/**
 * @brief A pile of cards.
 * 
 * A pile can be thought of as a generic collection of cards. This include a
 * discard pile, whose cards may or may not be reincorporated back into the deck
 * or the hands in any fashion.
 */
class Pile {
private:

    /**
     * @brief The cards within the pile.
     */
    std::vector<Card> m_Cards;

public:

    /**
     * @brief Construct a Pile object.
     */
    constexpr Pile() noexcept = default;
    
    /**
     * @brief Retrieve the number of cards within the pile.
     * @return The number of cards.
     */
    [[nodiscard]] constexpr std::uint8_t GetCardCount() const noexcept;
    
    /**
     * @brief Determine if the pile is empty or not.
     * @return True if the pile has no cards, false otherwise.
     */
    [[maybe_unused]] [[nodiscard]] constexpr bool IsEmpty() const noexcept;
    
    /**
     * @brief Add a card to the top of the pile.
     *
     * Cards are typically placed on the top of a pile.
     *
     * @param[in] card The new card to add.
     */
    constexpr void AddCardToTop(const Card card);
        
    /**
     * @brief Remove the top card from the pile.
     *
     * Cards are usually removed from piles in any fashion. Taking cards from
     * the top of the pile is valid and sufficient; provides best performance.
     *
     * @return The top card.
     */
    [[nodiscard]] constexpr Card PopTop() noexcept;
    
};



//------------------------------------------------------------------------------
// War-specific constants and functions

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



//------------------------------------------------------------------------------
// Main

int main() {
    PlayWarGame();
    return 0;
}



namespace {

//------------------------------------------------------------------------------
// Playing card with suit and rank

[[nodiscard]] constexpr Card::Rank Card::ValueAsRank(
    const std::uint8_t value
) noexcept {
  assert(value >= Card::RankAsValue(Card::Rank::Min));
  assert(value <= Card::RankAsValue(Card::Rank::Max));
  return static_cast<Card::Rank>(value);
}

[[nodiscard]] constexpr Card::Suit Card::ValueAsSuit(
    const std::uint8_t value
) noexcept {
  assert(value >= Card::SuitAsValue(Card::Suit::Min));
  assert(value <= Card::SuitAsValue(Card::Suit::Max));
  return static_cast<Card::Suit>(value);
}

[[nodiscard]] constexpr std::uint8_t Card::RankAsValue(
    const Card::Rank rank
) noexcept {
    return static_cast<std::uint8_t>(rank);
}

[[nodiscard]] constexpr std::uint8_t Card::SuitAsValue(
    const Card::Suit suit
) noexcept {
    return static_cast<std::uint8_t>(suit);
}

[[nodiscard]] std::string Card::RankAsName(const Card::Rank rank) {
    switch(rank) {
        case Card::Rank::Two:
        case Card::Rank::Three:
        case Card::Rank::Four:
        case Card::Rank::Five:
        case Card::Rank::Six:
        case Card::Rank::Seven:
        case Card::Rank::Eight:
        case Card::Rank::Nine:
        case Card::Rank::Ten:
            return std::to_string(Card::RankAsValue(rank));
        case Card::Rank::Jack:
            return "Jack";
        case Card::Rank::Queen:
            return "Queen";
        case Card::Rank::King:
            return "King";
        case Card::Rank::Ace:
            return "Ace";
    }
    return "Unknown card rank";
}

[[nodiscard]] std::string Card::SuitAsName(const Card::Suit suit) {
    switch(suit) {
        case Card::Suit::Spades:
            return "Spades";
        case Card::Suit::Hearts:
            return "Hearts";
        case Card::Suit::Diamonds:
            return "Diamonds";
        case Card::Suit::Clubs:
            return "Clubs";
    }
    return "Unknown card suit";
}


constexpr Card::Card(const Card::Rank rank, const Card::Suit suit) noexcept
    : m_Rank(rank), m_Suit(suit)
{}

[[nodiscard]] constexpr Card::Rank Card::GetRank() const noexcept {
    return m_Rank;
}

[[nodiscard]] constexpr Card::Suit Card::GetSuit() const noexcept {
    return m_Suit;
}

[[nodiscard]] constexpr std::uint8_t Card::GetValue() const noexcept {
    if (m_Rank == Card::Rank::Ace)
        return RankAsValue(Card::Rank::Max) + 1u; // Ace high
    return RankAsValue(m_Rank);
}

[[nodiscard]] constexpr bool Card::operator==(
    const Card& other
) const noexcept {
    return GetValue() == other.GetValue();
}

[[nodiscard]] constexpr bool Card::operator<(const Card& other) const noexcept {
    return GetValue() < other.GetValue();
}

[[nodiscard]] constexpr bool Card::operator>(const Card& other) const noexcept {
    return GetValue() > other.GetValue();
}



//------------------------------------------------------------------------------
// Deck of cards

/**
 * @brief A standard playing card deck.
 */
using StandardDeck = std::array<Card, kStandardDeckSize>;

/**
 * @brief A brand new playing card deck in new deck order (NDO).
 *
 * Generates at compile time via a lambda function.
 */
constexpr StandardDeck kBrandNewDeck = [](){
    constexpr std::uint8_t suitBeg = Card::SuitAsValue(Card::Suit::Min);
    constexpr std::uint8_t suitEnd = Card::SuitAsValue(Card::Suit::Max);
    constexpr std::uint8_t rankBeg = Card::RankAsValue(Card::Rank::Min);
    constexpr std::uint8_t rankEnd = Card::RankAsValue(Card::Rank::Max);
    std::size_t i = 0u;
    StandardDeck newDeck;
    for (std::uint8_t suit = suitBeg; suit <= suitEnd; suit++) {
        for (std::uint8_t rank = rankBeg; rank <= rankEnd; rank++) {
            newDeck[i++] = Card{
                Card::ValueAsRank(rank), Card::ValueAsSuit(suit)};
        }
    }
    return newDeck;
}();

Deck::Deck()
    : m_Cards(std::from_range, kBrandNewDeck)
{}

template <typename RandEngine>
void Deck::Shuffle(RandEngine& engine) {
    std::ranges::shuffle(m_Cards, engine); // may throw
}

[[maybe_unused]] [[nodiscard]]
constexpr std::uint8_t Deck::GetCardCount() const noexcept {
    const std::size_t cardCount = m_Cards.size();
    assert(cardCount <= kStandardDeckSize);
    return static_cast<std::uint8_t>(cardCount);
}

[[maybe_unused]] [[nodiscard]] constexpr bool Deck::IsEmpty() const noexcept {
    return m_Cards.empty();
}

[[nodiscard]] constexpr Card Deck::GetTop() const noexcept {
    return m_Cards.back();
}

[[nodiscard]] constexpr Card Deck::GetBottom() const noexcept {
    return m_Cards.front();
}

[[nodiscard]] constexpr Card Deck::PopTop() noexcept {
    Card topCard = GetTop();
    m_Cards.pop_back();
    return topCard;
}

[[maybe_unused]] [[nodiscard]] constexpr Card Deck::PopBottom() noexcept {
    Card bottomCard = GetBottom();
    auto bottomCardIt = m_Cards.begin();
    m_Cards.erase(bottomCardIt); // O(N)
    return bottomCard;
}



//------------------------------------------------------------------------------
// Hand of cards

[[nodiscard]] constexpr std::uint8_t Hand::GetCardCount() const noexcept {
    std::size_t size = m_Cards.size();
    assert(size <= kStandardDeckSize); // only 52 cards maximum in a game of War
    return static_cast<std::uint8_t>(size);
}

[[nodiscard]] constexpr bool Hand::IsEmpty() const noexcept {
    return m_Cards.empty();
}

constexpr void Hand::AddCardToTop(const Card card) {
    m_Cards.push_back(card);
}

constexpr void Hand::AddCardToBottom(const Card card) {
    auto bottomCardIt = m_Cards.begin();
    m_Cards.insert(bottomCardIt, card);
}

[[nodiscard]] constexpr Card Hand::GetTop() const noexcept {
     return m_Cards.back();
}

[[nodiscard]] constexpr Card Hand::PopTop() noexcept {
    Card topCard = GetTop();
    m_Cards.pop_back();
    return topCard;
}



//------------------------------------------------------------------------------
// Pile of cards

[[nodiscard]] constexpr std::uint8_t Pile::GetCardCount() const noexcept {
    std::size_t size = m_Cards.size();
    assert(size <= kStandardDeckSize); // only 52 cards maximum in a game of War
    return static_cast<std::uint8_t>(size);
}

[[maybe_unused]] [[nodiscard]] constexpr bool Pile::IsEmpty() const noexcept {
    return m_Cards.empty();
}

constexpr void Pile::AddCardToTop(const Card card) {
    m_Cards.push_back(card);
}

[[nodiscard]] constexpr Card Pile::PopTop() noexcept {
    Card topCard = m_Cards.back();
    m_Cards.pop_back();
    return topCard;
}



//------------------------------------------------------------------------------
// War-specific functions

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

