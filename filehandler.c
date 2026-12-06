/* filehandler.c : file input / output for the partner's cards */
#include <stdio.h>
#include "filehandler.h"

/* TODO (Day 4.4) savePartnerCards: write 'count' cards using fopen(fileName, mode).
   mode is "w" (overwrite) or "a" (append). Return 1 on success, 0 if fopen fails. */
int savePartnerCards(char *fileName, Card hand[], int count, char *mode)
{

	FILE *fp = fopen(fileName, mode);
	
	if (fp == NULL)
	{
		return 0;
	}


	for (int i = 0; i < count; i++)
	{
		if (fprintf(fp, "%d %d\n",hand[i].suit, hand[i].rank) < 0)
		{
			fclose(fp);
			return 0;
		}
	}

	if (fclose(fp) != 0)
	{
		return 0;
	}
	
	return 1;
}

/* TODO (Day 4.4) loadPartnerCards: read up to max cards, return how many. */
int loadPartnerCards(char *fileName, Card hand[], int max)
{
	FILE *fp = fopen(fileName, "r");
	
	if (fp == NULL)
	{
		return 0;
	}

	int n = 0;
	
	while (n < max)
	{
		if (fscanf(fp, "%d %d",&hand[n].suit,&hand[n].rank) != 2)
		{
			break;
		}
		if (hand[n].suit < 0 || hand[n].suit >= NUM_SUITS || hand[n].rank < 0 || hand[n].rank >= NUM_RANKS)
		{
			break;
		}

		n++;
	}
		
		
		fclose(fp);

return n;
    
}
