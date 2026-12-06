/* player.c : player actions */
#include <stdio.h>
#include "player.h"

/* TODO (Day 3.1) getValidMoves: fill valid[] with indexes of playable cards,
   return how many. ledSuit = -1 means the player is leading. */
int getValidMoves(Card hand[], int count, int ledSuit, int valid[])
{
    return 0;
}

/* TODO (Day 3.4) removeCardFromHand: remove hand[index], keep order, count-- */
void removeCardFromHand(Card hand[], int *count, int index)
{
}

void displayHand(Card hand[], int count)
{
    printf("Your cards:\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d) ", i + 1);
        printCard(hand[i]);
        printf("  ");
    }

    printf("\n");
}

int humanSelectTrump(void)
{
    int choice;
    int ch;

    while (1)
    {
        printf("\nSelect Trump Suit:\n");
        printf("1. Clubs\n");
        printf("2. Diamonds\n");
        printf("3. Hearts\n");
        printf("4. Spades\n");
        printf("Enter choice: ");

        int result = scanf("%d", &choice);

        if (result == EOF)
            return -1;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        if (result == 1 && choice >= 1 && choice <= 4)
        {
            return choice - 1;
        }

        printf("Invalid choice. Try again.\n");
    }
}
