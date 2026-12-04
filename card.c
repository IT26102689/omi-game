/* card.c : deck creation, shuffling, printing */
#include <stdio.h>
#include <stdlib.h>
#include "card.h"

/* TODO (Day 1.3) createDeck: fill deck[0..31] with all 32 different cards. */
void createDeck(Card deck[])
{
	int suit;
	int rank;
	int pos=0;

	for(suit=0; suit<NUM_SUITS; suit++)
	{
		for(rank=0; rank<NUM_RANKS; rank++)
		{
			deck[pos].suit=suit;
			deck[pos].rank=rank;

			pos++;

		}
	}
}

/* TODO (Day 1.5) shuffleDeck: randomly reorder the first n cards.
   Do NOT call srand here (call it once in main). */
void shuffleDeck(Card deck[], int n)
{
	int i,j;
	Card temp;

	for (i = n - 1; i > 0; i--)
{
	j = rand() % (i + 1);

	temp=deck[i];
	deck[i]=deck[j];
	deck[j]=temp;

}
}

/* TODO (Day 1.4) printCard: print one card like H10 or SK. */
void printCard(Card c)
{
	char suits[]={'C','D','H','S'};
	char ranks[8][3] ={"7","8","9","10","J","Q","K","A"};
	
	printf("%c%s",suits[c.suit],ranks[c.rank]);

}
