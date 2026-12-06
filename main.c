/* main.c : menu and match loop */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "filehandler.h"
#include "logger.h"

int main(int argc, char *argv[])
{
    /* TODO (Day 1.5): srand once (time or argv seed)
       TODO (Day 5.1): menu: New Game / Instructions / View Log / Exit
       TODO (Day 4.2): match loop until a team reaches WIN_SCORE */

	Card deck[DECK_SIZE];

	Card hands[NUM_PLAYERS][HAND_SIZE];
	int handCount[NUM_PLAYERS] = {0};
	int deckPos = 0;

	srand(time(NULL));

	createDeck(deck);

	shuffleDeck(deck, DECK_SIZE);

	//displayHand(deck, HAND_SIZE);
	dealCards(deck, &deckPos, hands, handCount, 4);
	displayHand(hands[0], handCount[0]);
	int trump = humanSelectTrump();
	if (trump == -1)
	       	return 0;
	printf("Selected trump: %d\n", trump);
	dealCards(deck, &deckPos, hands, handCount, 4);
	displayHand(hands[0], handCount[0]);

	int leader = 0;
	int teamTricks[2] = {0};
	
	for (int t = 0; t < HAND_SIZE; t++)
	{
	       	printf("\n===== Trick %d =====\n", t + 1);
	       
		int winner = playTrick(hands, handCount,leader, trump);
		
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


	/*for (int i=0; i<DECK_SIZE; i++)
	{
		printf("Card %d:Suit=%d,Rank=%d\n",i+1,deck[i].suit,deck[i].rank);


		printCard(deck[i]);
		printf(" ");

		if ((i + 1) % NUM_RANKS == 0)
		{
		       	printf("\n");
		}
	
	}*/


    return 0;
}
