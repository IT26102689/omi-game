/* game.h : dealing, trump, trick winner, scoring, game flow */
#ifndef GAME_H
#define GAME_H
#include "card.h"

void dealCards(Card deck[], int *deckPos, Card hands[NUM_PLAYERS][HAND_SIZE],
               int handCount[], int cardsEach);
int  computerSelectTrump(Card hand[], int count);          /* returns suit 0-3 */
int  determineTrickWinner(Card trick[], int trump);        /* returns position 0-3 */
void updateScores(int score[], int trickWins[], int trumpTeam, int *specialDeal);

/* TODO (Day 2-4): add your own prototypes here:
   humanSelectTrump, playTrick, playDeal, playMatch ... */

int playTrick(Card hands[NUM_PLAYERS][HAND_SIZE], int handCount[], int leader, int trump);

int playDeal(int score[], int *specialDeal, int selector);

void playMatch(void);

#endif
