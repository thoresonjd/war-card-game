/**
 * @file hand.hpp
 * @brief Hand of cards
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "card.hpp"
#include <cstdint>
#include <vector>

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
