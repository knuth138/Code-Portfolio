#ifndef CARD_DECK_H
#define CARD_DECK_H

const int NUM_CARDS          = 52;
const int NUM_CARDS_PER_SUIT = 13;

enum class CardSuit {
    CLUBS,
    HEARTS,
    SPADES,
    DIAMONDS
};

class Card {
private:
    CardSuit _suit;
    int      _rank;

public:
    Card(CardSuit suit, int rank);
    Card();
    CardSuit getSuit();
    int getRank();
    void setSuit(CardSuit suit);
    void setRank(int rank);
};

class CardDeck {
private:
    Card _deck[NUM_CARDS];
    int _num_cards = NUM_CARDS;
public:
    CardDeck(bool autoshuffle);
    void genNewDeck();
    void shuffle();
    int getNumCards();
    void drawCard(Card &card, bool shouldRemove);
};

#endif
