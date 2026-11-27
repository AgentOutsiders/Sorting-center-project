#ifndef BOX_H
#define BOX_H

#include "common.h"

/* We give the colour of an area */
const char *areaColor(AreaId areaId);

/* We draw the top of a box */
void printBoxTop(void);

/* We draw the bottom of a box */
void printBoxBottom(void);

/* We draw one line of a box: the text is padded to 30 characters */
void printBoxLine(const char *color, const char *text);

/* We show the prompt */
void printPrompt(void);

#endif
