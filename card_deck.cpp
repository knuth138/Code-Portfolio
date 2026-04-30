#include <cstdlib>
#include <iostream>
#include "card_deck.h"

// default constructor; defaults card to ace of spades
Card::Card() {
    _suit = CardSuit::SPADES;
    _rank = 1;
}

// preferred card constructor
// takes suit as CardSuit enum and rank as int
// rank must be in range 1 (ace) to 13 (king); 11, 12, 13 are court cards
Card::Card(CardSuit suit, int rank) {
    _suit = suit;
    // ensure rank is in proper range
    if (rank >= 1 && rank <= NUM_CARDS_PER_SUIT) {
        _rank = rank;
    } else {
        std::cerr << "Error: card rank out of range\n";
        // if invalid rank is received, set to ace
        _rank = 1;
    }
}

CardSuit Card::getSuit() {
    return _suit;
}

int Card::getRank() {
    return _rank;
}

void Card::setSuit(CardSuit suit) {
    _suit = suit;
}

void Card::setRank(int rank) {
    if (rank >= 1 && rank <= NUM_CARDS_PER_SUIT) {
        _rank = rank;
    } else {
        std::cerr << "Error: card rank out of range\n";
        _rank = 1;
    }
}

// generate list of 52 cards, initially in order; optionally shuffled
CardDeck::CardDeck(bool autoshuffle) {
    genNewDeck();
    if (autoshuffle) {
        shuffle();
    }
}

void CardDeck::genNewDeck() {
    _num_cards = NUM_CARDS;
    // gen cards sorted by rank within suit
    for (int i = 0; i < NUM_CARDS; i++) {
        _deck[i] = Card(static_cast<CardSuit>(i / NUM_CARDS_PER_SUIT), i % NUM_CARDS_PER_SUIT + 1);
    }
}

// shuffle cards randomly
void CardDeck::shuffle() {
    Card *shuffled_deck = new Card[_num_cards];
    int selected_card;

    for (int i = _num_cards; i > 0; i--) {
        // randomly select a card from old deck and add it to new deck
        selected_card = rand() % i;
        shuffled_deck[_num_cards - i] = _deck[selected_card];
        // slide up all later cards in deck
        for (int j = selected_card; j < i - 1; j++) {
            _deck[j] = _deck[j + 1];
        }
    }
    // set deck cards to new deck
    for (int i = 0; i < NUM_CARDS; i++) {
        _deck[i] = shuffled_deck[i];
    }
    delete shuffled_deck;
}

int CardDeck::getNumCards() {
    return _num_cards;
}

// pick the card off the top of the deck and optionally remove it
// card is chosen from the back of the array (highest index)
// card is returned via reference; Card object must already be extant
void CardDeck::drawCard(Card &card, bool shouldRemove) {
    Card &top_card = _deck[_num_cards - 1];
    // decrement num_cards if card is removed
    if (shouldRemove) {
        _num_cards--;
    }
    // copy topmost card to new card object
    card.setSuit(top_card.getSuit());
    card.setRank(top_card.getRank());
}
