/* card.h : Card type, constants, deck functions */
#ifndef CARD_H
#define CARD_H

#define NUM_PLAYERS 4
#define HAND_SIZE   8
#define DECK_SIZE   32
#define WIN_SCORE   10
#define NUM_SUITS   4
#define NUM_RANKS   8

/* suit: 0=Clubs 1=Diamonds 2=Hearts 3=Spades
   rank: 0=7 1=8 2=9 3=10 4=J 5=Q 6=K 7=A      */
typedef struct {
    int suit;
    int rank;
} Card;

void createDeck(Card deck[]); //creating 32 cards
void shuffleDeck(Card deck[], int n);
void printCard(Card c);

#endif
