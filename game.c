/* game.c : game rules and flow */
#include <stdio.h>
#include "game.h"
#include "player.h"

/* TODO (Day 2.2) dealCards: give 'cardsEach' cards to every player.
   deckPos must move forward; handCount[] must grow. */
void dealCards(Card deck[], int *deckPos, Card hands[NUM_PLAYERS][HAND_SIZE],
               int handCount[], int cardsEach)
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

/* TODO (Day 2.3) computerSelectTrump: suit that appears most in hand. */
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

/* TODO (Day 3.3) determineTrickWinner: position (0-3) of the winning card. */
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

/* TODO (Day 4.2) updateScores: team 0 = Players 1,3   team 1 = Players 2,4
   trickWins[] = tricks won this deal. Handle draw / special deal / +1 / +2. */
void updateScores(int score[], int trickWins[], int trumpTeam, int *specialDeal)
{
}

int playTrick(Card hands[NUM_PLAYERS][HAND_SIZE],
              int handCount[], int leader, int trump)
{
    Card trick[NUM_PLAYERS];

    int ledSuit = -1;
    int player, index;

    for (int i = 0; i < NUM_PLAYERS; i++)
    {
        player = (leader + i) % NUM_PLAYERS;

        if (player == 0)
        {
            index = getHumanMove(hands[player],
                        handCount[player], ledSuit);
        }
        else if (player == 2)
        {
            index = partnerStrategy(hands[player],
                        handCount[player], ledSuit, trump);
        }
        else
        {
            index = opponentStrategy(hands[player],
                        handCount[player], ledSuit, trump);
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

        removeCardFromHand(hands[player],
                           &handCount[player], index);
    }

    int winnerIndex = determineTrickWinner(trick, trump);

    int winner = (leader + winnerIndex) % NUM_PLAYERS;

    printf("Player %d wins the trick!\n", winner + 1);

    return winner;
}
