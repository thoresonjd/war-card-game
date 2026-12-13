/**
 * @file card.hpp
 * @brief Playing card with suit and rank
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <cassert>
#include <cstdint>
#include <string>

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
