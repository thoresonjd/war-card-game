/**
 * @file pile.hpp
 * @brief Pile of cards
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "card.hpp"
#include <cstdint>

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
