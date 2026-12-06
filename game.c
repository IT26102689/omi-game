/* game.c : game rules and flow */
#include <stdio.h>
#include "game.h"
#include "player.h"
#include <stdlib.h>
#include "filehandler.h"
#include "logger.h"

/*dealCards: giving 'cardsEach' cards to every player.
   deckPos must move forward; handCount[] must grow. */
void dealCards(Card deck[], int *deckPos, Card hands[NUM_PLAYERS][HAND_SIZE],int handCount[], int cardsEach)
{
         int player, k;

    for (player = 0; player < NUM_PLAYERS; player++)
    {
        for (k = 0; k < cardsEach; k++)
        {
            hands[player][handCount[player]] = deck[*deckPos];

            handCount[player]++;
            (*deckPos)++;
        }
    }
}




/*computerSelectTrump: suit that appears most in hand. */
int computerSelectTrump(Card hand[], int count)
{
        int suitCount[NUM_SUITS] = {0};
        int bestSuit = 0;

        for (int i = 0; i < count; i++)
        {
                suitCount[hand[i].suit]++;
        }

        for (int i = 1; i < NUM_SUITS; i++)
        {
                if (suitCount[i] > suitCount[bestSuit])
                {
                        bestSuit = i;
                }
        }

        return bestSuit;

}




/*determineTrickWinner: position (0-3) of the winning card. */
int determineTrickWinner(Card trick[], int trump)
{

        int winner = 0;

for (int i = 1; i < NUM_PLAYERS; i++)
{
    if (trick[i].suit == trick[winner].suit)
    {
        if (trick[i].rank > trick[winner].rank)
        {
            winner = i;
        }
    }
    else if (trick[i].suit == trump)
    {
        winner = i;
    }
}

return winner;

}




/*updateScores: team 0 = Players 1,3   team 1 = Players 2,4
   trickWins[] = tricks won this deal. Handle draw / special deal / +1 / +2. */
void updateScores(int score[], int trickWins[], int trumpTeam, int *specialDeal)
{

        if (trickWins[0] == trickWins[1])
        {
                *specialDeal = 1;
                return;
        }

        int winner;

        if (trickWins[0] > trickWins[1])
        {
                winner = 0;
        }

        else
        {
                winner = 1;
        }

        if (*specialDeal == 1)
        {
                score[winner] += 2;
        }

        else if (winner == trumpTeam)
        {
                score[winner] += 1;
        }

        else
        {
                score[winner] += 2;
        }

        *specialDeal = 0;

}





int playTrick(Card hands[NUM_PLAYERS][HAND_SIZE], int handCount[], int leader, int trump)
{
    Card trick[NUM_PLAYERS];

    int ledSuit = -1;
    int player, index;

    for (int i = 0; i < NUM_PLAYERS; i++)
    {
        player = (leader + i) % NUM_PLAYERS;

        if (player == 0)
        {
            index = getHumanMove(hands[player], handCount[player], ledSuit);
        }
        else if (player == 2)
        {
                int loaded = loadPartnerCards("partner_cards.txt",hands[player], HAND_SIZE);
                if (loaded != handCount[player])
                {
                        printf("Error loading partner cards.\n");
                        return -1;
                }

                index = partnerStrategy(hands[player],handCount[player], ledSuit, trump);
        }
        else
        {
            index = opponentStrategy(hands[player], handCount[player], ledSuit, trump);
        }

        if (index == -1)
            return -1;

        trick[i] = hands[player][index];

        if (i == 0)
        {
            ledSuit = trick[i].suit;
        }

        printf("Player %d played: ", player + 1);
        printCard(trick[i]);
        printf("\n");

        logCardPlay(player, trick[i]);

        removeCardFromHand(hands[player], &handCount[player], index);

        if (player == 2)
        {
                if (!savePartnerCards("partner_cards.txt",hands[player],handCount[player], "w"))
                {
                        printf("Error updating partner cards.\n");
                        return -1;
                }
        }
    }

    int winnerIndex = determineTrickWinner(trick, trump);

    int winner = (leader + winnerIndex) % NUM_PLAYERS;

    printf("Player %d wins the trick!\n", winner + 1);

    logTrickWinner(winner);

    return winner;
}





int playDeal(int score[], int *specialDeal, int selector)
{
    Card deck[DECK_SIZE];
    Card hands[NUM_PLAYERS][HAND_SIZE];

    int handCount[NUM_PLAYERS] = {0};
    int deckPos = 0;
    int teamTricks[2] = {0};
    int trump;

    const char *suitNames[] = {"Clubs", "Diamonds", "Hearts", "Spades"};

    createDeck(deck);
    shuffleDeck(deck, DECK_SIZE);

    dealCards(deck, &deckPos, hands, handCount, 4);

    if (!savePartnerCards("partner_cards.txt",hands[2], 4, "w"))
    {
            printf("Error saving partner cards.\n");
            return 0;
    }

    printf("Trump selector: Player %d\n", selector + 1);

    if (selector == 0)
    {
        displayHand(hands[0], handCount[0]);
        trump = humanSelectTrump();
    }
    else
    {
        trump = computerSelectTrump(hands[selector],handCount[selector]);
    }

    if (trump == -1)
        return 0;

    printf("Selected trump: %s\n", suitNames[trump]);

    logTrump(selector, trump);

    dealCards(deck, &deckPos, hands, handCount, 4);

    int leader = selector;

    if (!savePartnerCards("partner_cards.txt",&hands[2][4], 4, "a"))
    {
            printf("Error appending partner cards.\n");
            return 0;
    }

    for (int t = 0; t < HAND_SIZE; t++)
    {
        printf("\n===== Trick %d ====\n", t + 1);

        int winner = playTrick(hands, handCount, leader, trump);

        if (winner == -1)
            return 0;

        teamTricks[winner % 2]++;
        leader = winner;

        printf("Team 1 tricks: %d\n", teamTricks[0]);
        printf("Team 2 tricks: %d\n", teamTricks[1]);
    }

    printf("\nDeal completed!\n");
    printf("Team 1: %d tricks\n", teamTricks[0]);
    printf("Team 2: %d tricks\n", teamTricks[1]);

    updateScores(score, teamTricks, selector % 2, specialDeal);

    logDealResult(teamTricks);

    return 1;
}





void playMatch(void)
{
    int score[2] = {0};
    int specialDeal = 0;
    int selector = 0;
    int dealNumber = 1;

    while (score[0] < WIN_SCORE && score[1] < WIN_SCORE)
    {
        printf("\n==== Deal %d =====\n", dealNumber);

        if (specialDeal == 1)
            printf("Special deal!\n");

        if (playDeal(score, &specialDeal, selector) == 0)
            return;

        printf("\n===== MATCH SCORE =====\n");
        printf("Team 1: %d points\n", score[0]);
        printf("Team 2: %d points\n", score[1]);

        logScores(score);

        selector = (selector + 1) % NUM_PLAYERS;
        dealNumber++;
    }

    if (score[0] >= WIN_SCORE)
    {
            printf("\nTeam 1 wins the match!\n");
            logFinalResult(0);
    }
    else
    {
            printf("\nTeam 2 wins the match!\n");
            logFinalResult(1);
    }


}
