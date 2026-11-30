/* test_day2.c : self-check for Day 2 (dealing + computer trump). */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "card.h"      /* Card, constants, createDeck, shuffleDeck */
#include "game.h"      /* dealCards, computerSelectTrump (or wherever you put them) */

int main(void)
{
    Card deck[DECK_SIZE];
    Card hands[NUM_PLAYERS][HAND_SIZE];
    int handCount[NUM_PLAYERS] = {0, 0, 0, 0};
    int deckPos = 0, seen[4][8] = {{0}};
    int p, c, s, r;
    Card h1[4] = {{2, 0}, {2, 5}, {3, 7}, {0, 1}};   /* two Hearts, one Spade, one Club */
    Card h2[4] = {{0, 3}, {0, 4}, {0, 6}, {1, 2}};   /* three Clubs */

    createDeck(deck);
    srand(7);
    shuffleDeck(deck, DECK_SIZE);

    dealCards(deck, &deckPos, hands, handCount, 4);   /* phase 1: 4 cards each */
    assert(deckPos == 16);
    for (p = 0; p < NUM_PLAYERS; ++p)
        assert(handCount[p] == 4);

    dealCards(deck, &deckPos, hands, handCount, 4);   /* phase 2: 4 more each */
    assert(deckPos == 32);
    for (p = 0; p < NUM_PLAYERS; ++p) {
        assert(handCount[p] == 8);
        for (c = 0; c < HAND_SIZE; ++c)
            seen[hands[p][c].suit][hands[p][c].rank]++;
    }
    for (s = 0; s < 4; ++s)
        for (r = 0; r < 8; ++r)
            assert(seen[s][r] == 1);                  /* nobody got a duplicate */

    assert(computerSelectTrump(h1, 4) == 2);          /* Hearts has the most cards */
    assert(computerSelectTrump(h2, 4) == 0);          /* Clubs has the most cards */

    printf("Day 2 tests passed\n");
    return 0;
}
