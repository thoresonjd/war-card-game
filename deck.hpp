/**
 * @file deck.hpp
 * @brief Deck of cards
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "card.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <vector>

/**
 * @brief The number of cards in a standard playing card deck.
 */
constexpr std::size_t kStandardDeckSize = 52;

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

namespace {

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

} // anonymous namespace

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
