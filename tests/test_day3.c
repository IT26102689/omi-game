/* test_day3.c : self-check for Day 3 (valid moves, trick winner, remove card).
 * Suits: 0=Clubs 1=Diamonds 2=Hearts 3=Spades.  Ranks: 0=7 1=8 2=9 3=10 4=J 5=Q 6=K 7=A */
#include <stdio.h>
#include <assert.h>
#include "card.h"
#include "game.h"
#include "player.h"

int main(void)
{
    Card hand[4] = {{3, 1}, {3, 4}, {2, 2}, {0, 7}};          /* S8 SJ H9 CA */
    int valid[HAND_SIZE], n;
    Card t1[4] = {{3, 2}, {3, 6}, {3, 0}, {3, 7}};            /* S9 SK S7 SA        */
    Card t2[4] = {{3, 2}, {2, 0}, {3, 7}, {3, 6}};            /* S9 H7 SA SK        */
    Card t3[4] = {{3, 2}, {2, 0}, {2, 5}, {3, 7}};            /* S9 H7 HQ SA        */
    Card t4[4] = {{1, 3}, {0, 7}, {3, 7}, {1, 4}};            /* D10 CA SA DJ       */
    Card t5[4] = {{3, 1}, {3, 4}, {3, 0}, {3, 3}};            /* S8 SJ S7 S10       */
    Card five[5] = {{0, 0}, {1, 1}, {2, 2}, {3, 3}, {0, 4}};
    int count = 5;

    n = getValidMoves(hand, 4, 3, valid);                     /* Spades led */
    assert(n == 2 && valid[0] == 0 && valid[1] == 1);
    n = getValidMoves(hand, 4, 1, valid);                     /* Diamonds led, none held */
    assert(n == 4);
    n = getValidMoves(hand, 4, -1, valid);                    /* leading: anything goes */
    assert(n == 4);

    assert(determineTrickWinner(t1, 2) == 3);                 /* T1: highest led suit   */
    assert(determineTrickWinner(t2, 2) == 1);                 /* T2: small trump cuts   */
    assert(determineTrickWinner(t3, 2) == 2);                 /* T3: highest trump      */
    assert(determineTrickWinner(t4, 2) == 3);                 /* T4: off-suit Ace loses */
    assert(determineTrickWinner(t5, 3) == 1);                 /* T5: led suit is trump  */

    removeCardFromHand(five, &count, 2);                      /* remove the middle card */
    assert(count == 4);
    assert(five[2].suit == 3 && five[2].rank == 3);           /* later cards shifted left */
    assert(five[3].suit == 0 && five[3].rank == 4);

    printf("Day 3 tests passed\n");
    return 0;
}
