/* main.c : menu and match loop */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "filehandler.h"
#include "logger.h"

/*int main(int argc, char *argv[])
{
       TODO (Day 1.5): srand once (time or argv seed)
       TODO (Day 5.1): menu: New Game / Instructions / View Log / Exit
       TODO (Day 4.2): match loop until a team reaches WIN_SCORE 

	int score[2] = {0};
	int specialDeal = 0;
	int trumpTeam = 0;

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




	updateScores(score, teamTricks, trumpTeam, &specialDeal);
	
	printf("\n===== MATCH SCORE =====\n");
	printf("Team 1: %d points\n", score[0]);
	printf("Team 2: %d points\n", score[1]);
	
	if (specialDeal == 1)
	{
		printf("Next deal is a special deal!\n");
	}


	for (int i=0; i<DECK_SIZE; i++)
	{
		printf("Card %d:Suit=%d,Rank=%d\n",i+1,deck[i].suit,deck[i].rank);


		printCard(deck[i]);
		printf(" ");

		if ((i + 1) % NUM_RANKS == 0)
		{
		       	printf("\n");
		}
	
	}


    return 0;
}*/

void showInstructions(void)
{
    printf("\n===== OMI INSTRUCTIONS =====\n");

    printf("1. Four players form two teams.\n");
    printf("2. Players 1 and 3 form Team 1.\n");
    printf("3. Players 2 and 4 form Team 2.\n");
    printf("4. Each player receives eight cards.\n");
    printf("5. Trump is selected after the first four cards.\n");
    printf("6. Follow the led suit whenever possible.\n");
    printf("7. Trump cards beat non-trump cards.\n");
    printf("8. The trick winner leads the next trick.\n");
    printf("9. Each deal contains eight tricks.\n");
    printf("10. The first team to reach 10 points wins.\n");

    printf("\nScoring:\n");
    printf("Trump selecting team wins: 1 point.\n");
    printf("Other team wins: 2 points.\n");
    printf("Draw: Next deal becomes special.\n");
    printf("Special deal winner: 2 points.\n\n");
}


void viewGameLog(void)
{
    FILE *fp = fopen("game_log.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo game log available.\n");
        return;
    }

    int ch;

    printf("\n===== GAME LOG =====\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
    }

    fclose(fp);

    printf("\n");
}



/*int main(int argc, char *argv[])
{
    srand(time(NULL));

    playMatch();

    return 0;
}*/

int main(int argc, char *argv[])
{
    srand(time(NULL));

    int choice;
    int ch;

    while (1)
    {
        printf("\n========================\n");
        printf("        OMI GAME\n");
        printf("========================\n");

        printf("1. New Game\n");
        printf("2. Instructions\n");
        printf("3. View Game Log\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        int result = scanf("%d", &choice);

        if (result == EOF)
            return 0;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        if (result != 1)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                playMatch();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                viewGameLog();
                break;

            case 4:
                printf("Thank you for playing Omi!\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
