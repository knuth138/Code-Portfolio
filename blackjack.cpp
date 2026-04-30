#include <cstdio>
#include <cstring>
#include <ctime>
#include <iostream>
#include "card_deck.h"

const char *SUITS[] = {"Clubs", "Hearts", "Spades", "Diamonds"};
const char *RANKS[] = {"", "Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};

int sumCards(Card *deck, int num_cards);

// print all cards (save one of the dealer's) to stdout
// args are the dealer's deck (card array), player's deck (ditto), and the
// number of cards in both as ints
void printCards(Card *dealer_deck, Card *player_deck, int dealer_cards, int player_cards, bool show_dealers_cards) {
    std::cout << "Dealer's cards:" << std::endl;
    if (show_dealers_cards) {
        std::cout << RANKS[dealer_deck[0].getRank()] << " of " << SUITS[static_cast<int>(dealer_deck[0].getSuit())];
    } else {
        std::cout << "[REDACTED]";
    }
    // start from index 1 since first of dealer's cards is censored
    for (int i = 1; i < dealer_cards; i++) {
        std::cout << ", " << RANKS[dealer_deck[i].getRank()] << " of " << SUITS[static_cast<int>(dealer_deck[i].getSuit())];
    }
    std::cout << std::endl << std::endl << "Player's cards:" << std::endl;
    for (int i = 0; i < player_cards; i++) {
        std::cout << RANKS[player_deck[i].getRank()] << " of " << SUITS[static_cast<int>(player_deck[i].getSuit())];
        if (i < player_cards - 1) {
            std::cout << ", ";
        } else {
            std::cout << std::endl;
        }
    }
    std::cout << "Total value: " << sumCards(player_deck, player_cards) << std::endl << std::endl;
}

// calculates the sum of an array of card objects
int sumCards(Card *deck, int num_cards) {
    int total = 0;
    int aces  = 0;
    int rank;

    for (int i = 0; i < num_cards; i++) {
        rank = deck[i].getRank();
        // aces must be handled specially; also, court cards count as 10
        if (rank != 1 && rank <= 10) {
            total += rank;
        } else if (rank > 10) {
            total += 10;
        } else {
            aces += 1;
        }
    }
    // only one ace can be 11, and only if it would not make total > 21
    if (aces >= 1 && total <= 10) {
        total += 11;
        total += aces - 1;
    } else {
        total += aces;
    }
    return total;
}

// take input from player on whether to take another card or stay
// returns true if player wants another card; false for stay
bool getPlayerChoice() {
    bool want_another_card;
    bool invalid_input = true;
    char player_input[10];

    std::cout << "Do you want to take another card (y/n)?" << std::endl;
    while (invalid_input) {
        if (!fgets(player_input, 10, stdin)) {
            // in case of error (e.g. eof), empty string and reset buffer
            player_input[0] = '\0';
            clearerr(stdin);
        }
        for (int i = 0; i < 10; i++) {
            if (player_input[i] == '\n') {
                player_input[i] = '\0';
                break;
            }
        }
        if (strncmp(player_input, "y", 1) == 0 || strncmp(player_input, "Y", 1) == 0) {
            want_another_card = true;
            invalid_input = false;
        } else if (strncmp(player_input, "n", 1) == 0 || strncmp(player_input, "N", 1) == 0) {
            want_another_card = false;
            invalid_input = false;
        } else {
            std::cerr << "Error: unknown response '" << player_input << "'. Try again." << std::endl;
        }
    }
    return want_another_card;
}

// ask the player if they wish to continue
bool willContinue() {
    bool will_continue;
    bool invalid_input = true;
    char player_input[10];

    std::cout << "Do you wish to continue (y/n)?" << std::endl;
    while (invalid_input) {
        if (!fgets(player_input, 10, stdin)) {
            player_input[0] = '\0';
            clearerr(stdin);
        }
        for (int i = 0; i < 10; i++) {
            if (player_input[i] == '\n') {
                player_input[i] = '\0';
                break;
            }
        }
        if (strncmp(player_input, "y", 1) == 0 || strncmp(player_input, "Y", 1) == 0) {
            will_continue = true;
            invalid_input = false;
        } else if (strncmp(player_input, "n", 1) == 0 || strncmp(player_input, "N", 1) == 0) {
            will_continue = false;
            invalid_input = false;
        } else {
            std::cerr << "Error: unknown response `" << player_input << "'. Try again." << std::endl;
        }
    }
    return will_continue;
}

// check if deck is empty, and generate new deck if so
// if force, regen deck regardless
void regenEmptyDeck(CardDeck &deck, bool force) {
    if (deck.getNumCards() <= 0 || force) {
        std::cout << "Deck is empty! Getting a new deck..." << std::endl;
        deck.genNewDeck();
        deck.shuffle();
    }
}

int main() {
    srand(time(NULL));
    CardDeck deck   = CardDeck(true);
    bool game_over  = false;
    bool round_over = false;
    Card dealer_deck[10];
    Card player_deck[10];
    int dealer_cards  = 0;
    int player_cards  = 0;
    int dealer_total  = 0;
    int player_total  = 0;
    bool dealer_stays = false;
    bool player_stays = false;
    int dealer_wins   = 0;
    int player_wins   = 0;

    // main game loop
    while (!game_over) {
        // round 1: two cards are dealt each for dealer and player
        if (deck.getNumCards() < 4) {
            regenEmptyDeck(deck, true);
        }
        deck.drawCard(dealer_deck[0], true);
        deck.drawCard(player_deck[0], true);
        deck.drawCard(dealer_deck[1], true);
        deck.drawCard(player_deck[1], true);
        regenEmptyDeck(deck, false);
        dealer_cards = 2;
        player_cards = 2;
        dealer_total = sumCards(dealer_deck, dealer_cards);
        player_total = sumCards(player_deck, player_cards);
        // round loop
        while (!round_over) {
            // show cards
            printCards(dealer_deck, player_deck, dealer_cards, player_cards, false);
            player_stays = (!player_stays) ? (!getPlayerChoice()) : true;
            // if player chooses to take another card
            if (!player_stays) {
                // draw new card for player
                deck.drawCard(player_deck[player_cards++], true);
                regenEmptyDeck(deck, false);
                player_total = sumCards(player_deck, player_cards);
            }
            // dealer stays at 16 or above
            dealer_stays = (!dealer_stays) ? (dealer_total >= 16) : true;
            if (!dealer_stays) {
                deck.drawCard(dealer_deck[dealer_cards++], true);
                regenEmptyDeck(deck, false);
                dealer_total = sumCards(dealer_deck, dealer_cards);
            }
            // check for end of round
            if (player_total > 21 || dealer_total > 21 || (player_stays && dealer_stays)) {
                round_over = true;
                player_stays = false;
                dealer_stays = false;
            }
        }
        printCards(dealer_deck, player_deck, dealer_cards, player_cards, true);
        std::cout << "Dealer's total: " << dealer_total << std::endl;
        std::cout << "Player's total: " << player_total << std::endl;
        // determine winner
        if (player_total > 21 && dealer_total > 21) {
            std::cout << "Both players bust! Tie!" << std::endl;
        } else if (player_total > 21) {
            std::cout << "You bust! Dealer wins!" << std::endl;
            dealer_wins += 1;
        } else if (dealer_total > 21) {
            std::cout << "Dealer busts! You win!" << std::endl;
            player_wins += 1;
        } else if (player_total > dealer_total) {
            std::cout << "You win!" << std::endl;
            player_wins += 1;
        } else if (player_total < dealer_total) {
            std::cout << "Dealer wins!" << std::endl;
            dealer_wins += 1;
        } else {
            std::cout << "Tie!" << std::endl;
        }
        std::cout << std::endl << "Your wins: " << player_wins << std::endl;
        std::cout << "Dealer's wins: " << dealer_wins << std::endl << std::endl;
        // ask the player whether they want to continue
        game_over = !willContinue();
        if (!game_over) {
            dealer_cards = 0;
            player_cards = 0;
            dealer_total = 0;
            player_total = 0;
            round_over   = false;
        }
        std::cout << std::endl;
    }
    std::cout << "Total wins: " << player_wins << std::endl;
    std::cout << "Total losses: " << dealer_wins << std::endl;
    return 0;
}
