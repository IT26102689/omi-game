/* logger.h : game log functions */
#ifndef LOGGER_H
#define LOGGER_H

/*prototypes for logTrump, logCardPlay, logTrickWinner,
   logDealResult, logScores, logFinalResult ... */

#include "card.h"

void logTrump(int selector, int trump);
void logCardPlay(int player, Card card);
void logTrickWinner(int winner);
void logDealResult(int tricks[]);
void logScores(int score[]);
void logFinalResult(int winner);

#endif
