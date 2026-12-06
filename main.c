/* main.c : menu and match loop */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "game.h"
#include "player.h"
#include "filehandler.h"
#include "logger.h"

void showInstructions(void)
{
    printf("\n===== OMI INSTRUCTIONS =====\n");

    printf("1. four players form two teams.\n");
    printf("2. players 1 and 3 form team 1.\n");
    printf("3. players 2 and 4 form team 2.\n");
    printf("4. each player receives eight cards.\n");
    printf("5. trump is selected after the first four cards.\n");
    printf("6. follow the led suit whenever possible.\n");
    printf("7. trump cards beat non-trump cards.\n");
    printf("8. the trick winner leads the next trick.\n");
    printf("9. each deal contains eight tricks.\n");
    printf("10. the first team to reach 10 points wins.\n");

    printf("\nScoring:\n");
    printf("trump selecting team wins: 1 point.\n");
    printf("other team wins: 2 points.\n");
    printf("draw: next deal becomes special.\n");
    printf("special deal winner: 2 points.\n\n");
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




int main(void)
{
    srand(time(NULL));

    int choice;
    int ch;

    while (1)
    {
        printf("\n========================\n");
        printf("      OMI GAME\n");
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
