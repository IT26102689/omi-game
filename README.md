# Omi Game (SE1012 Programming Methodology)

Student: najar R.M.F.   ID: IT26102689

## How to compile
    gcc main.c card.c game.c player.c filehandler.c logger.c -o omi -Wall

## How to run
    ./omi

## Game rules (short)
Omi is a 4-player trick-taking game played with a 32-card deck
(7 to A in four suits). Player 1 (human) and Player 3 (computer partner)
form Team 1; Players 2 and 4 (computer opponents) form Team 2.
Each player gets 8 cards: 4 first, then the trump suit is chosen,
then the remaining 4. Players must follow the led suit if they can.
The highest card of the led suit wins the trick, unless a trump is
played, in which case the highest trump wins. A deal has 8 tricks;
the team with 5 or more tricks wins the deal. If the team that chose
trump wins, it gets 1 point; if it loses, the other team gets 2 points.
A 4-4 draw makes the next deal a special deal worth 2 points to the
winner. The first team to reach 10 points wins the match.

## My assumptions (rules the assignment does not state)
1. Who leads the first trick after the first deal: the player who
   selected the trump suit leads.
2. What happens if a special deal is also a draw: the next deal is
   also a special deal, until one team wins.
3. How the computer chooses the trump suit: it picks the suit that
   appears most often in its first 4 cards.
4. Partner file format and when it is updated: Player 3's cards are
   saved in partner_cards.txt after each dealing phase, and a card is
   removed from the file when it is played.
5. Invalid input handling: the program shows an error message and
   asks again; it does not crash.

## Files
- main.c : program entry point and main game loop
- card.h / card.c : Card structure, deck creation, shuffle, card display
- game.h / game.c : trick winner, scoring, deal and match logic
- player.h / player.c : human input and computer strategies
- filehandler.h / filehandler.c : partner card file read/update
- logger.h / logger.c : writing game activity to the log file

## Generated files
partner_cards.txt, game_log.txt

- partner_cards.txt: Stores the computer partner's remaining cards.
- game_log.txt: Records game activities and results.

## Main Menu
1. New Game
2. Instructions
3. View Game Log
4. Exit

## Testing
Run the automated tests using:

    bash run_tests.sh

Test results:
- Day 1: Passed
- Day 2: Passed
- Day 3: Passed
- Day 4: Passed

## Additional Implementation Details
- Trump selection rotates between Players 1, 2, 3 and 4.
- Card suits are represented using integers 0 to 3.
- Card ranks are represented using integers 0 to 7.
- The match ends when a team reaches or exceeds 10 points.
- Game logs are stored in append mode.
