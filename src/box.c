/* General functions */
#include <stdio.h>

/* Project files */
#include "box.h"

/* We give the colour of an area */
const char *areaColor(AreaId areaId)
{
    switch (areaId)
    {
        case AREA_A: return COLOR_GREEN;
        case AREA_B: return COLOR_ORANGE;
        case AREA_C: return COLOR_BLUE;
        default:     return COLOR_RESET;
    }
}

/* We draw the top of a box */
void printBoxTop(void)
{
    printf("  ┌────────────────────────────────┐\n");
}

/* We draw the bottom of a box */
void printBoxBottom(void)
{
    printf("  └────────────────────────────────┘\n");
}

/* We draw one line of a box: the text is padded to 30 characters */
void printBoxLine(const char *color, const char *text)
{
    printf("  │ %s%-30.30s%s │\n", color, text, COLOR_RESET);
}

/* We show the prompt */
void printPrompt(void)
{
    printf("> ");
    fflush(stdout);
}
