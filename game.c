/* game.c : game rules and flow */
#include <stdio.h>
#include "game.h"

/* TODO (Day 2.2) dealCards: give 'cardsEach' cards to every player.
   deckPos must move forward; handCount[] must grow. */
void dealCards(Card deck[], int *deckPos, Card hands[NUM_PLAYERS][HAND_SIZE],
               int handCount[], int cardsEach)
{
}

/* TODO (Day 2.3) computerSelectTrump: suit that appears most in hand. */
int computerSelectTrump(Card hand[], int count)
{
    return 0;
}

/* TODO (Day 3.3) determineTrickWinner: position (0-3) of the winning card. */
int determineTrickWinner(Card trick[], int trump)
{
    return 0;
}

/* TODO (Day 4.2) updateScores: team 0 = Players 1,3   team 1 = Players 2,4
   trickWins[] = tricks won this deal. Handle draw / special deal / +1 / +2. */
void updateScores(int score[], int trickWins[], int trumpTeam, int *specialDeal)
{
}
