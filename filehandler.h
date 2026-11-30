/* filehandler.h : partner cards file */
#ifndef FILEHANDLER_H
#define FILEHANDLER_H
#include "card.h"

int savePartnerCards(char *fileName, Card hand[], int count, char *mode);
int loadPartnerCards(char *fileName, Card hand[], int max);

#endif
