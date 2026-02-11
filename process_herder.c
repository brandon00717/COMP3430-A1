//-----------------------------------------
// NAME: Brandon Narine
// STUDENT NUMBER: 7894367
// COURSE: COMP 3430, SECTION: A01
// INSTRUCTOR: Saulo dos Santos
// ASSIGNMENT: assignment 1, QUESTION: question 2a
//
// REMARKS: This program manages processes
//
//-----------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_WORKERS 100
#define CONFIG_FILENAME "config.txt"

// Global flags for signal handling
volatile sig_atomic_t keepRunning = 1;
volatile sig_atomic_t reloadConfiguration = 0;

// Track worker PIDs
pid_t workerPids[MAX_WORKERS];
int currentWorkerCount = 0;


// Handler for the Main Process (SIGINT & SIGHUP)
void handleSupervisorSignals(int signo) {
    if (signo == SIGINT) {
        keepRunning = 0;
    } else if (signo == SIGHUP) {
        reloadConfiguration = 1;
    }
    signal(signo, handleSupervisorSignals);
}

// Handler for the Worker Process (SIGINT)
void handleWorkerSignal(int signo) {
    (void)signo; // Silence unused parameter warning
    printf("Worker %d: Received SIGINT, cleaning up and exiting.\n", getpid());
    exit(0);
}

// Helper Function to read file
int readConfigFile() {
    FILE *file = fopen(CONFIG_FILENAME, "r");
    if (!file) {
        perror("Failed to open config file");
        return currentWorkerCount;
    }
    int targetCount;
    if (fscanf(file, "%d", &targetCount) != 1) {
        printf("Error reading config file value.\n");
        targetCount = currentWorkerCount;
    }
    fclose(file);
    return targetCount;
}

// just a random task function
void workerTask() {
    if (signal(SIGINT, handleWorkerSignal) == SIG_ERR) {
        perror("signal error");
        exit(1);
    }

    printf("Worker %d: Started work.\n", getpid());

    while (1) {
        sleep(1);
    }
}

// function to adjust workers from config
void adjustWorkers(int targetCount) {
    if (targetCount != currentWorkerCount) {
        printf("Supervisor: Adjusting worker count to %d.\n", targetCount);
    }

    // Case 1: Need more workers
    if (targetCount > currentWorkerCount) {
        int workersToCreate = targetCount - currentWorkerCount;
        for (int i = 0; i < workersToCreate; i++) {
            if (currentWorkerCount >= MAX_WORKERS) {
                printf("Max workers reached.\n");
                break;
            }

            pid_t pid = fork();
            if (pid < 0) {
                perror("Fork failed");
            } else if (pid == 0) {
                workerTask();
                exit(0);
            } else {
                workerPids[currentWorkerCount] = pid;
                currentWorkerCount++;
            }
        }
    }
    // Case 2: Need fewer workers
    else if (targetCount < currentWorkerCount) {
        int workersToRemove = currentWorkerCount - targetCount;
        for (int i = 0; i < workersToRemove; i++) {
            pid_t pidToRemove = workerPids[currentWorkerCount - 1];

            kill(pidToRemove, SIGINT);
            waitpid(pidToRemove, NULL, 0);

            currentWorkerCount--;
        }
    }
}

int main() {
    if (signal(SIGINT, handleSupervisorSignals) == SIG_ERR) {
        perror("signal error");
        return 1;
    }
    if (signal(SIGHUP, handleSupervisorSignals) == SIG_ERR) {
        perror("signal error");
        return 1;
    }

    printf("Process Herder Started (PID: %d). Use 'kill -HUP %d' to reload config.\n", getpid(), getpid());

    int targetCount = readConfigFile();
    adjustWorkers(targetCount);

    while (keepRunning) {
        if (reloadConfiguration) {
            reloadConfiguration = 0;
            printf("Supervisor: SIGHUP received. Reading config...\n");
            targetCount = readConfigFile();
            adjustWorkers(targetCount);
        }
        sleep(1);
    }

    printf("\nSupervisor: SIGINT received. Shutting down all workers...\n");
    adjustWorkers(0);

    printf("Supervisor: All workers exited. Goodbye.\n");
    return 0;
}
