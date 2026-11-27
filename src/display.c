/* General functions */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* System calls */
#include <unistd.h>
#include <sys/types.h>

/* Named pipe */
#include <sys/stat.h>
#include <fcntl.h>

/* Signals */
#include <signal.h>

/* Project files */
#include "common.h"
#include "box.h"

/* Time */
#include <time.h>

/* We store the stop request */
volatile sig_atomic_t stopRequested = 0;

/* We store the center state request */
volatile sig_atomic_t stateRequested = 0;

/* We raise the stop flag when the signal arrives */
void handleStop(int signal)
{
    stopRequested = 1;
}

/* We raise the state flag when the signal arrives */
void handleState(int signal)
{
    stateRequested = 1;
}

/* We convert an area id into its letter */
static char areaIdToChar(AreaId areaId)
{
    switch (areaId)
    {
        case AREA_A: 
            return 'A';

        case AREA_B: 
            return 'B';

        case AREA_C: 
            return 'C';

        default: 
            return '?';
    }
}


/* We show the last package and the center state in a box */
static void showStatistics(const CenterStatistics *stats)
{
    char text[64];
    const Package *lastPackage = &stats->lastPackageReceived;

    printBoxTop();

    /* We show the area of the last package, in its colour */
    snprintf(text, sizeof(text), "[Zone %c]", areaIdToChar(lastPackage->packageDestination));
    printBoxLine(areaColor(lastPackage->packageDestination), text);

    snprintf(text, sizeof(text), "   Package : %u", lastPackage->packageId);
    printBoxLine(COLOR_RESET, text);

    snprintf(text, sizeof(text), "   Weight  : %.2f kg", lastPackage->packageWeight);
    printBoxLine(COLOR_RESET, text);

    printBoxLine(COLOR_RESET, "");

    /* We show the global state of the center */
    printBoxLine(COLOR_RESET, "[Center]");

    snprintf(text, sizeof(text), "   Packages     : %d / %d", stats->numberOfPackageProcessed, TARGET_PACKAGES);
    printBoxLine(COLOR_RESET, text);

    snprintf(text, sizeof(text), "   Total weight : %.2f kg", stats->totalWeight);
    printBoxLine(COLOR_RESET, text);

    printBoxBottom();

    /* We leave a blank line and show the prompt again */
    printf("\n");
    printPrompt();
}

/* We show the center state after the state request*/
static void showState(const CenterStatistics *stats)
{
    char text[64];
    printBoxTop();

    /* We show all the area states in the correct area colour */
    for (int i = 0; i < AREA_COUNT; i++)
    {
        snprintf(text, sizeof(text), "[Zone %c]", areaIdToChar(AREA_A + i));
        printBoxLine(areaColor(AREA_A + i), text);

        snprintf(text, sizeof(text), "   Packages     : %d", stats->areas[i].totalPackages);
        printBoxLine(COLOR_RESET, text);

        snprintf(text, sizeof(text), "   Total weight : %.2f kg", stats->areas[i].totalWeight);
        printBoxLine(COLOR_RESET, text);

        printBoxLine(COLOR_RESET, "");
    }
    
    /* We show the global state of the center */
    printBoxLine(COLOR_RESET, "[Center]");

    snprintf(text, sizeof(text), "   Packages     : %d / %d", stats->numberOfPackageProcessed, TARGET_PACKAGES);
    printBoxLine(COLOR_RESET, text);

    snprintf(text, sizeof(text), "   Total weight : %.2f kg", stats->totalWeight);
    printBoxLine(COLOR_RESET, text);

    printBoxBottom();

    /* We leave a blank line and show the prompt again */
    printf("\n");
    printPrompt();
}

/* We write a separator line at the start of each session */
static void logSessionStart(void)
{
    /* We create the logs folder if it does not exist */
    if (mkdir("logs", 0777) == -1 && errno != EEXIST)
    {
        perror("mkdir");
        return;
    }

    /* We open the log file in append mode */
    FILE *logFile = fopen("logs/packages.log", "a");
    if (logFile == NULL)
    {
        perror("fopen");
        return;
    }

    /* We get the current local time */
    time_t currentTime = time(NULL);
    struct tm *timeInfo = localtime(&currentTime);

    /* We format the time into a readable string */
    char timeBuffer[26];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);

    /* We write the separator line */
    fprintf(logFile, "\n<================== New session : %s ==================>\n", timeBuffer);

    /* We close the file, which saves the line on disk */
    fclose(logFile);
}


/* We write the last package into the log file */
static void logPackage(const CenterStatistics *stats)
{
    /* We create the logs folder if it does not exist */
    if (mkdir("logs", 0777) == -1 && errno != EEXIST)
    {
        perror("mkdir");
        return;
    }

    /* We open the log file in append mode */
    FILE *logFile = fopen("logs/packages.log", "a");
    if (logFile == NULL)
    {
        perror("fopen");
        return;
    }

    /* We get the current local time */
    time_t currentTime = time(NULL);
    struct tm *timeInfo = localtime(&currentTime);

    /* We format the time into a readable string */
    char timeBuffer[26];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);

    /* We write one line for the package */
    fprintf(logFile, "Date : %s | Package ID : %u | Area : %c | Weight : %.2f kg\n", timeBuffer, stats->lastPackageReceived.packageId, areaIdToChar(stats->lastPackageReceived.packageDestination), stats->lastPackageReceived.packageWeight);

    /* We close the file, which saves the line on disk */
    fclose(logFile);
}


int main(int argc, char *argv[])
{
    /* We create the named pipe from sorting */
    if (mkfifo(FIFO_SORTING_TO_DISPLAY, 0600) == -1)
    {
        /* We ignore the error if the pipe already exists */
        if (errno != EEXIST)
        {
            perror("mkfifo");
            exit(EXIT_FAILURE);
        }
    }

    /* We prepare the stop request handler */
    struct sigaction stopAction;
    sigemptyset(&stopAction.sa_mask);
    stopAction.sa_flags = 0;
    stopAction.sa_handler = handleStop;

    /* We link the handler to SIGTERM */
    if (sigaction(SIGTERM, &stopAction, NULL) == -1)
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    /* We prepare the state request handler */
    struct sigaction stateAction;
    sigemptyset(&stateAction.sa_mask);
    stateAction.sa_flags = 0;
    stateAction.sa_handler = handleState;

    /* We link the handler to SIGUSR1 */
    if (sigaction(SIGUSR1, &stateAction, NULL) == -1)
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    
    /* We open the named pipe for reading */
    int fifoFd = open(FIFO_SORTING_TO_DISPLAY, O_RDONLY);
    if (fifoFd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }

    /* We mark the start of a new session in the log file */
    logSessionStart();

    /* We read the center state until sorting closes the pipe */
    CenterStatistics centerStatistics = {0};
    while (!stopRequested)
    {
        /* We show the state if it was requested */
        if(stateRequested)
        {
            stateRequested = 0;
            showState(&centerStatistics);
        }

        ssize_t nbRead = read(fifoFd, &centerStatistics, sizeof(centerStatistics));

        /* We received a new state */
        if(nbRead > 0)
        {
            showStatistics(&centerStatistics);
            logPackage(&centerStatistics);
        }

        /* A signal interrupted the waiting read: we loop again to handle the signal */
        else if (nbRead == -1 && errno == EINTR)
        {
            continue;
        }

        /* Sorting closed the pipe: we stop */
        else if (nbRead == 0)
        {
            break;
        }

        /* A real error happened */
        else
        {
            perror("read");
            break;
        }
    }
    
    /* We empty the pipe after SIGTERM */
    while (read(fifoFd, &centerStatistics, sizeof(centerStatistics)) > 0)
    {
        /* We show the states that were still waiting in the pipe */
        showStatistics(&centerStatistics);
        logPackage(&centerStatistics);
    }

    /* We close the named pipe */
    close(fifoFd);
    return EXIT_SUCCESS;
}