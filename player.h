/* player.h : hands, valid moves, human input, computer strategies */
#ifndef PLAYER_H
#define PLAYER_H
#include "card.h"

int  getValidMoves(Card hand[], int count, int ledSuit, int valid[]);
void removeCardFromHand(Card hand[], int *count, int index);

/* TODO (Day 1.4 / 3.2 / 4.5): add prototypes for displayHand, getHumanMove,
   opponentStrategy, partnerStrategy ... */

void displayHand(Card hand[], int count);


int humanSelectTrump(void);

int getHumanMove(Card hand[], int count, int ledSuit);

int opponentStrategy(Card hand[], int count, int ledSuit, int trump);

int partnerStrategy(Card hand[], int count, int ledSuit, int trump);

#endif
