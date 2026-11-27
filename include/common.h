#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdarg.h>

/* We define the package target */
#define TARGET_PACKAGES 20

/* We define the named pipe from main to sorting */
#define FIFO_MAIN_TO_SORTING "main_to_sorting.fifo"

/* We define the named pipe from sorting to display */
#define FIFO_SORTING_TO_DISPLAY "sorting_to_display.fifo"


/* We define the ANSI colour codes for the terminal */
#define COLOR_RESET   "\033[0m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_ORANGE  "\033[38;5;208m"
#define COLOR_RED     "\033[31m"

/* We define the width of the text inside a box */
#define BOX_TEXT_WIDTH 30


/* We declare the destination areas */
typedef enum
{
    /* Area A */
    AREA_A,

    /* Area B */
    AREA_B,

    /* Area C */
    AREA_C,

    /* Number of areas, not a real area */
    AREA_COUNT
}
AreaId;


/* We declare the statistics of an area */
typedef struct
{
    /* We store the area id */
    AreaId areaName;

    /* We count the packages received */
    int totalPackages;

    /* We add up the weight received */
    float totalWeight;
}
Area;


/* We declare a package */
typedef struct
{
    /* We store the id */
    uint32_t packageId;

    /* We store the destination area */
    AreaId packageDestination;

    /* We store the weight */
    float packageWeight;
}
Package;


/* We declare the global state of the center */
typedef struct
{
    /* We count the packages processed */
    int numberOfPackageProcessed;

    /* We add up the weight processed */
    float totalWeight;

    /* We keep the last package */
    Package lastPackageReceived;

    /* We store areas A, B, C */
    Area areas[AREA_COUNT];

    /* We mark a reply to ETAT (1) or a new package (0) */
    int isStateRequest;
}
CenterStatistics;

#endif