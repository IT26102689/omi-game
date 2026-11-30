/* test_day4.c : self-check for Day 4 (scoring + partner file).
 * Teams: index 0 = Team 1 (Players 1 and 3), index 1 = Team 2 (Players 2 and 4). */
#include <stdio.h>
#include <assert.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "filehandler.h"

void runCase(int s0, int s1, int sp, int w0, int w1, int trumpTeam,
             int expect0, int expect1, int expectSpecial)
{
    int score[2], wins[2], special = sp;

    score[0] = s0;  score[1] = s1;
    wins[0] = w0;   wins[1] = w1;
    updateScores(score, wins, trumpTeam, &special);
    assert(score[0] == expect0 && score[1] == expect1 && special == expectSpecial);
}

int main(void)
{
    Card in[8] = {{0, 0}, {1, 1}, {2, 2}, {3, 3}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    Card out[8];
    int n, i;

    runCase(0, 0, 0,  5, 3,  0,   1, 0, 0);    /* S1: selector team wins        -> +1 */
    runCase(0, 0, 0,  3, 5,  0,   0, 2, 0);    /* S2: selector team loses       -> other +2 */
    runCase(0, 0, 0,  6, 2,  1,   2, 0, 0);    /* S3: Team 2 selected, Team 1 won -> +2 */
    runCase(0, 0, 0,  4, 4,  0,   0, 0, 1);    /* S4: draw -> next deal special */
    runCase(0, 0, 1,  3, 5,  0,   0, 2, 0);    /* S5: special deal -> winner +2 */
    runCase(0, 0, 1,  4, 4,  0,   0, 0, 1);    /* S6: special deal drawn again  */
    runCase(9, 0, 0,  6, 2,  1,  11, 0, 0);    /* S7: 9 + 2 = 11 (>= 10 ends match) */

    savePartnerCards("test_partner.txt", in, 4, "w");        /* phase 1 cards */
    savePartnerCards("test_partner.txt", in + 4, 4, "a");    /* phase 2 cards appended */
    n = loadPartnerCards("test_partner.txt", out, 8);
    assert(n == 8);
    for (i = 0; i < 8; ++i)
        assert(out[i].suit == in[i].suit && out[i].rank == in[i].rank);

    removeCardFromHand(out, &n, 0);                          /* partner plays a card */
    savePartnerCards("test_partner.txt", out, n, "w");       /* rewrite the file */
    n = loadPartnerCards("test_partner.txt", out, 8);
    assert(n == 7 && out[0].suit == 1 && out[0].rank == 1);

    printf("Day 4 tests passed\n");
    return 0;
}
