/* test_day1.c : self-check for Day 1 (deck + shuffle).
 * Include YOUR header where Card, DECK_SIZE, createDeck, shuffleDeck live.
 * Assumed: Card has int fields suit (0-3) and rank (0-7).            */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "card.h"

int sameCard(Card a, Card b)
{
    return a.suit == b.suit && a.rank == b.rank;
}

int main(void)
{
    Card deck[DECK_SIZE], fresh[DECK_SIZE], again[DECK_SIZE];
    int seen[4][8] = {{0}}, seen2[4][8] = {{0}};
    int i, s, r, samePlace = 0;

    createDeck(deck);
    for (i = 0; i < DECK_SIZE; ++i) {
        assert(deck[i].suit >= 0 && deck[i].suit < 4);
        assert(deck[i].rank >= 0 && deck[i].rank < 8);
        seen[deck[i].suit][deck[i].rank]++;
    }
    for (s = 0; s < 4; ++s)
        for (r = 0; r < 8; ++r)
            assert(seen[s][r] == 1);               /* 32 different cards */

    createDeck(fresh);
    srand(42);
    shuffleDeck(deck, DECK_SIZE);
    for (i = 0; i < DECK_SIZE; ++i) {
        if (sameCard(deck[i], fresh[i]))
            samePlace++;
        seen2[deck[i].suit][deck[i].rank]++;
    }
    assert(samePlace < 10);                        /* order really changed */
    for (s = 0; s < 4; ++s)
        for (r = 0; r < 8; ++r)
            assert(seen2[s][r] == 1);              /* still the same 32 cards */

    createDeck(again);
    srand(42);
    shuffleDeck(again, DECK_SIZE);
    for (i = 0; i < DECK_SIZE; ++i)
        assert(sameCard(deck[i], again[i]));       /* same seed = same shuffle */

    printf("Day 1 tests passed\n");
    return 0;
}
