/* logger.c : writes game events to game_log.txt (append mode) */
#include <stdio.h>
#include "logger.h"

/* TODO (Day 4.3): fopen("game_log.txt", "a") -> check NULL -> fprintf -> fclose */

void logTrump(int selector, int trump)
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    fprintf(fp, "Player %d selected trump: %d\n",
            selector + 1, trump);

    fclose(fp);
}

void logCardPlay(int player, Card card)
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    char suits[] = {'C', 'D', 'H', 'S'};

    char ranks[8][3] = {
        "7", "8", "9", "10", "J", "Q", "K", "A"
    };

    fprintf(fp, "Player %d played: %c%s\n",
            player + 1,
            suits[card.suit],
            ranks[card.rank]);

    fclose(fp);
}

void logTrickWinner(int winner)
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    fprintf(fp, "Player %d wins the trick.\n",
            winner + 1);

    fclose(fp);
}


void logDealResult(int tricks[])
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    fprintf(fp, "Deal result: Team 1 = %d, Team 2 = %d\n",
            tricks[0], tricks[1]);

    fclose(fp);
}

void logScores(int score[])
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    fprintf(fp, "Match score: Team 1 = %d, Team 2 = %d\n",
            score[0], score[1]);

    fclose(fp);
}


void logFinalResult(int winner)
{
    FILE *fp = fopen("game_log.txt", "a");

    if (fp == NULL)
        return;

    fprintf(fp, "Team %d wins the match!\n\n",
            winner + 1);

    fclose(fp);
}

