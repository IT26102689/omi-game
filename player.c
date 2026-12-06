/* player.c : player actions */
#include <stdio.h>
#include "player.h"

/* TODO (Day 3.1) getValidMoves: fill valid[] with indexes of playable cards,
   return how many. ledSuit = -1 means the player is leading. */
int getValidMoves(Card hand[], int count, int ledSuit, int valid[])
{
    int n = 0;

    for (int i = 0; i < count; i++)
    {
        if (hand[i].suit == ledSuit)
        {
            valid[n] = i;
            n++;
        }
    }

    if (n == 0 || ledSuit == -1)
    {
        for (int i = 0; i < count; i++)
        {
            valid[i] = i;
        }

        n = count;
    }

    return n;
}

/* TODO (Day 3.4) removeCardFromHand: remove hand[index], keep order, count-- */
void removeCardFromHand(Card hand[], int *count, int index)
{

    for (int i = index; i < *count - 1; i++)
    {
        hand[i] = hand[i + 1];
    }

    (*count)--;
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

int getHumanMove(Card hand[], int count, int ledSuit)
{
    int valid[HAND_SIZE];
    int n = getValidMoves(hand, count, ledSuit, valid);

    int choice, ch;

    if (n == 0)
        return -1;

    displayHand(hand, count);

    printf("Playable cards: ");

    for (int i = 0; i < n; i++)
    {
        printf("%d ", valid[i] + 1);
    }

    printf("\n");

    while (1)
    {
        printf("Select a card: ");

        int result = scanf("%d", &choice);

        if (result == EOF)
            return -1;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        if (result == 1 && choice >= 1 && choice <= count)
        {
            for (int i = 0; i < n; i++)
            {
                if (choice - 1 == valid[i])
                {
                    return choice - 1;
                }
            }
        }

        printf("Invalid card. Try again.\n");
    }
}




int opponentStrategy(Card hand[], int count,
                     int ledSuit, int trump)
{
    int valid[HAND_SIZE];
    int n = getValidMoves(hand, count, ledSuit, valid);

    if (n == 0)
        return -1;

    int best = valid[0];

    for (int i = 1; i < n; i++)
    {
        int current = valid[i];

        if (hand[current].suit == trump &&
            hand[best].suit != trump)
        {
            best = current;
        }
        else if (hand[current].suit == hand[best].suit &&
                 hand[current].rank > hand[best].rank)
        {
            best = current;
        }
    }

    return best;
}





int partnerStrategy(Card hand[], int count,
                    int ledSuit, int trump)
{
    int valid[HAND_SIZE];
    int n = getValidMoves(hand, count, ledSuit, valid);

    if (n == 0)
        return -1;

    int best = valid[0];

    for (int i = 1; i < n; i++)
    {
        int current = valid[i];

        if (hand[current].suit != trump &&
            hand[best].suit == trump)
        {
            best = current;
        }
        else if (hand[current].suit == hand[best].suit &&
                 hand[current].rank < hand[best].rank)
        {
            best = current;
        }
    }

    return best;
}

