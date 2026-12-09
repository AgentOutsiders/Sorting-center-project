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

/* Time */
#include <time.h>

/* Project files */
#include "common.h"
#include "box.h"

/* We define how many recent packages the dashboard shows */
#define HISTORY_SIZE 5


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
        case AREA_A: return 'A';
        case AREA_B: return 'B';
        case AREA_C: return 'C';
        default:     return '?';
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


/* We show the state of every area and of the center, after a state request */
static void showState(const CenterStatistics *stats)
{
    char text[64];

    printBoxTop();

    /* We show the state of each area, in its colour */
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
    fprintf(logFile, "Date : %s | Package ID : %u | Area : %c | Weight : %.2f kg\n",
            timeBuffer,
            stats->lastPackageReceived.packageId,
            areaIdToChar(stats->lastPackageReceived.packageDestination),
            stats->lastPackageReceived.packageWeight);

    /* We close the file, which saves the line on disk */
    fclose(logFile);
}


/* We add a package at the top of the history, the newest first */
static void addToHistory(Package recentPackages[], int *recentCount, Package package)
{
    /* We shift the packages down to free the first case */
    int last = (*recentCount < HISTORY_SIZE) ? *recentCount : HISTORY_SIZE - 1;
    for (int i = last; i > 0; i--)
    {
        recentPackages[i] = recentPackages[i - 1];
    }

    /* We put the new package in the first case */
    recentPackages[0] = package;

    /* We count it, until the history is full */
    if (*recentCount < HISTORY_SIZE)
    {
        (*recentCount)++;
    }
}


/* We write the center state into the web dashboard page */
static void writeDashboard(const CenterStatistics *stats, const Package recentPackages[], int recentCount)
{
    /* We open the page in write mode, which replaces the old one */
    FILE *file = fopen("web/dashboard.html", "w");

    /* We stop quietly if the page can't be written: the web page is optional */
    if (file == NULL)
    {
        return;
    }

    /* We compute the width of the progress bar, in percent */
    int progressPercent = (stats->numberOfPackageProcessed * 100) / TARGET_PACKAGES;
    if (progressPercent > 100)
    {
        progressPercent = 100;
    }

    /* We write the head of the page */
    fprintf(file, "<!DOCTYPE html>\n");
    fprintf(file, "<html lang=\"en\">\n");
    fprintf(file, "<head>\n");
    fprintf(file, "    <meta charset=\"UTF-8\">\n");
    fprintf(file, "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n");
    fprintf(file, "    <link rel=\"stylesheet\" href=\"style.css\">\n");
    fprintf(file, "    <link rel=\"icon\" type=\"image/png\" href=\"images/carton.png\">\n");
    fprintf(file, "    <title>Dashboard</title>\n");
    fprintf(file, "</head>\n");
    fprintf(file, "<body>\n");

    /* We write the header with the logo and the title */
    fprintf(file, "    <header class=\"header\">\n");
    fprintf(file, "        <img class=\"logo\" src=\"images/carton.png\" alt=\"Logo\">\n");
    fprintf(file, "        <h1>Sorting Center Project</h1>\n");
    fprintf(file, "    </header>\n");
    fprintf(file, "    <main class=\"dashboard\">\n");

    /* We write the progress bar towards the target */
    fprintf(file, "        <section class=\"progress\">\n");
    fprintf(file, "            <h2>Progress</h2>\n");
    fprintf(file, "            <div class=\"bar\">\n");
    fprintf(file, "                <div class=\"bar-fill\" style=\"width: %d%%;\"></div>\n", progressPercent);
    fprintf(file, "            </div>\n");
    fprintf(file, "            <p>%d / %d packages</p>\n", stats->numberOfPackageProcessed, TARGET_PACKAGES);
    fprintf(file, "        </section>\n");

    /* We write the key figures: packages and total weight */
    fprintf(file, "        <div class=\"stats\">\n");
    fprintf(file, "            <section class=\"stat stat-packages\">\n");
    fprintf(file, "                <h3>Packages</h3>\n");
    fprintf(file, "                <p class=\"value\">%d</p>\n", stats->numberOfPackageProcessed);
    fprintf(file, "            </section>\n");
    fprintf(file, "            <section class=\"stat stat-weight\">\n");
    fprintf(file, "                <h3>Total weight</h3>\n");
    fprintf(file, "                <p class=\"value\">%.2f kg</p>\n", stats->totalWeight);
    fprintf(file, "            </section>\n");

    /* We write the last package, or None if there is no package yet */
    fprintf(file, "            <section class=\"stat stat-last\">\n");
    fprintf(file, "                <h3>Last package</h3>\n");

    if (stats->numberOfPackageProcessed > 0)
    {
        char areaLetter = areaIdToChar(stats->lastPackageReceived.packageDestination);

        fprintf(file, "                <p class=\"value\">ID : %u | Zone : <span class=\"area-%c\">%c</span></p>\n",
                stats->lastPackageReceived.packageId, areaLetter + ('a' - 'A'), areaLetter);
        fprintf(file, "                <p>%.2f kg</p>\n", stats->lastPackageReceived.packageWeight);
    }
    else
    {
        fprintf(file, "                <p class=\"value\">None</p>\n");
    }

    fprintf(file, "            </section>\n");
    fprintf(file, "        </div>\n");

    /* We write the stats of the three areas */
    fprintf(file, "        <div class=\"zones\">\n");
    fprintf(file, "            <section class=\"zone zone-a\">\n");
    fprintf(file, "                <h3>Zone A</h3>\n");
    fprintf(file, "                <p>Packages : %d</p>\n", stats->areas[AREA_A].totalPackages);
    fprintf(file, "                <p>Total weight : %.2f kg</p>\n", stats->areas[AREA_A].totalWeight);
    fprintf(file, "            </section>\n");
    fprintf(file, "            <section class=\"zone zone-b\">\n");
    fprintf(file, "                <h3>Zone B</h3>\n");
    fprintf(file, "                <p>Packages : %d</p>\n", stats->areas[AREA_B].totalPackages);
    fprintf(file, "                <p>Total weight : %.2f kg</p>\n", stats->areas[AREA_B].totalWeight);
    fprintf(file, "            </section>\n");
    fprintf(file, "            <section class=\"zone zone-c\">\n");
    fprintf(file, "                <h3>Zone C</h3>\n");
    fprintf(file, "                <p>Packages : %d</p>\n", stats->areas[AREA_C].totalPackages);
    fprintf(file, "                <p>Total weight : %.2f kg</p>\n", stats->areas[AREA_C].totalWeight);
    fprintf(file, "            </section>\n");
    fprintf(file, "        </div>\n");

    /* We write the history table header */
    fprintf(file, "        <section class=\"history\">\n");
    fprintf(file, "            <h2>Recent packages</h2>\n");
    fprintf(file, "            <table>\n");
    fprintf(file, "                <tr>\n");
    fprintf(file, "                    <th>Number</th>\n");
    fprintf(file, "                    <th>Zone</th>\n");
    fprintf(file, "                    <th>Weight</th>\n");
    fprintf(file, "                </tr>\n");

    /* We write one row per recent package, or a message if there is none */
    if (recentCount > 0)
    {
        for (int i = 0; i < recentCount; i++)
        {
            fprintf(file, "                <tr>\n");
            fprintf(file, "                    <td>%u</td>\n", recentPackages[i].packageId);
            fprintf(file, "                    <td>%c</td>\n", areaIdToChar(recentPackages[i].packageDestination));
            fprintf(file, "                    <td>%.2f kg</td>\n", recentPackages[i].packageWeight);
            fprintf(file, "                </tr>\n");
        }
    }
    else
    {
        fprintf(file, "                <tr>\n");
        fprintf(file, "                    <td colspan=\"3\" style=\"text-align:center;\">No packages yet</td>\n");
        fprintf(file, "                </tr>\n");
    }

    fprintf(file, "            </table>\n");
    fprintf(file, "        </section>\n");
    fprintf(file, "    </main>\n");

    /* We write the footer with the team */
    fprintf(file, "    <footer class=\"footer\">\n");
    fprintf(file, "        <p>Peignier Maxime - Danrée Alexis - Herlin Yanis</p>\n");
    fprintf(file, "        <p>IUT Robert Schuman - 2026-2027</p>\n");
    fprintf(file, "    </footer>\n");
    fprintf(file, "</body>\n");
    fprintf(file, "</html>\n");

    /* We close the file, which saves the page on disk */
    fclose(file);
}


/* We show, log and publish a new state received from sorting */
static void handleNewState(const CenterStatistics *stats, Package recentPackages[], int *recentCount)
{
    showStatistics(stats);
    logPackage(stats);
    addToHistory(recentPackages, recentCount, stats->lastPackageReceived);
    writeDashboard(stats, recentPackages, *recentCount);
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

    /* We start with an empty center state */
    CenterStatistics centerStatistics = {0};

    /* We keep the last packages for the dashboard history */
    Package recentPackages[HISTORY_SIZE];
    int recentCount = 0;

    /* We write an empty dashboard at launch */
    writeDashboard(&centerStatistics, recentPackages, recentCount);

    /* We read the center state until sorting closes the pipe or asks us to stop */
    while (!stopRequested)
    {
        /* We show the state if it was requested */
        if (stateRequested)
        {
            stateRequested = 0;
            showState(&centerStatistics);
        }

        ssize_t nbRead = read(fifoFd, &centerStatistics, sizeof(centerStatistics));

        /* We received a new state */
        if (nbRead > 0)
        {
            handleNewState(&centerStatistics, recentPackages, &recentCount);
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

    /* We empty the pipe after SIGTERM, to handle the states still waiting */
    while (read(fifoFd, &centerStatistics, sizeof(centerStatistics)) > 0)
    {
        handleNewState(&centerStatistics, recentPackages, &recentCount);
    }

    /* We close the named pipe */
    close(fifoFd);
    return EXIT_SUCCESS;
}