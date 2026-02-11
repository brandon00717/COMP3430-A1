//-----------------------------------------
// NAME: Brandon Narine
// STUDENT NUMBER: 7894367
// COURSE: COMP 3430, SECTION: A01
// INSTRUCTOR: Saulo dos Santos
// ASSIGNMENT: assignment 1, QUESTION: question 2b
//
// REMARKS: This program manages threads
//
//-----------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <errno.h>

#define MAX_WORKERS 100
#define CONFIG_FILENAME "config.txt"

// Global flags
volatile sig_atomic_t keepRunning = 1;
volatile sig_atomic_t reloadConfiguration = 0;

// Thread Management
pthread_t workerThreads[MAX_WORKERS];
// Communication flags: 1 = run, 0 = stop
volatile int workerKeepAliveFlags[MAX_WORKERS];
int currentWorkerCount = 0;

// Struct to pass ID to thread
typedef struct {
    int id;
} workerArgs;

// Signal Handler
void handleSignals(int signo) {
    if (signo == SIGINT) {
        keepRunning = 0;
    } else if (signo == SIGHUP) {
        reloadConfiguration = 1;
    }
    signal(signo, handleSignals);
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
        targetCount = currentWorkerCount;
    }
    fclose(file);
    return targetCount;
}

// The task the worker thread performs
void* workerRoutine(void* arg) {
    workerArgs* args = (workerArgs*)arg;
    int myId = args->id;
    free(args); // Clean up the argument struct

    printf("Thread %lu: Started work (Index %d).\n", pthread_self(), myId);

    // 1. Work Loop: check our specific keepAlive flag
    while (workerKeepAliveFlags[myId]) {
        // Sleep for a bit to simulate work
        sleep(1);
    }

    // 2. Cleanup and Exit
    printf("Thread %lu: Stopping as requested.\n", pthread_self());
    return NULL;
}

// function to adjust worker count from config file
void adjustWorkers(int targetCount) {
    if (targetCount != currentWorkerCount) {
        printf("Supervisor: Adjusting thread count to %d.\n", targetCount);
    }

    // Case 1: Need more threads
    if (targetCount > currentWorkerCount) {
        int workersToCreate = targetCount - currentWorkerCount;
        for (int i = 0; i < workersToCreate; i++) {
            if (currentWorkerCount >= MAX_WORKERS) break;

            // Prepare arguments
            workerArgs* args = malloc(sizeof(workerArgs));
            if (args == NULL) {
                perror("Malloc failed");
                break;
            }
            args->id = currentWorkerCount;

            // Set flag to true BEFORE creation
            workerKeepAliveFlags[currentWorkerCount] = 1;

            if (pthread_create(&workerThreads[currentWorkerCount], NULL, workerRoutine, args) != 0) {
                perror("Failed to create thread");
                free(args);
                workerKeepAliveFlags[currentWorkerCount] = 0;
            } else {
                currentWorkerCount++;
            }
        }
    }
    // Case 2: Need fewer threads
    else if (targetCount < currentWorkerCount) {
        int workersToRemove = currentWorkerCount - targetCount;
        for (int i = 0; i < workersToRemove; i++) {
            int targetIndex = currentWorkerCount - 1;

            // 1. Tell thread to stop (Inter-thread communication)
            workerKeepAliveFlags[targetIndex] = 0;

            // 2. Wait for thread to exit
            pthread_join(workerThreads[targetIndex], NULL);

            currentWorkerCount--;
        }
    }
}

int main() {
    if (signal(SIGINT, handleSignals) == SIG_ERR) {
        perror("signal error");
        return 1;
    }
    if (signal(SIGHUP, handleSignals) == SIG_ERR) {
        perror("signal error");
        return 1;
    }

    printf("Thread Herder Started (PID: %d). Use 'kill -HUP %d' to reload config.\n", getpid(), getpid());

    // Initial load
    int targetCount = readConfigFile();
    adjustWorkers(targetCount);

    // Main Loop
    while (keepRunning) {
        if (reloadConfiguration) {
            reloadConfiguration = 0;
            printf("Supervisor: SIGHUP received. Reading config...\n");
            targetCount = readConfigFile();
            adjustWorkers(targetCount);
        }
        sleep(1);
    }

    // Cleanup
    printf("\nSupervisor: SIGINT received. Joining all threads...\n");
    adjustWorkers(0); // Scale down to 0 to join everyone

    printf("Supervisor: All threads exited. Goodbye.\n");
    return 0;
}
