#ifndef CONDITION_H
#define CONDITION_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h> 
#include <time.h>

#define MAX_ON_BRIDGE 4
#define NUM_STUDENTS  10

typedef struct {
    int onBridge;
    int currentDir;  //-1=vacío, 0=right, 1=left

    pthread_mutex_t lock;
    pthread_cond_t canCross[2];

    double totalWait;
    int    waitCount;
} Bridge;

typedef struct {
    int id;
    int direction;
} StudentArgs;

void initBridge();
void accessBridge(int studentId, int dir);
void exitBridge(int studentId);
void printStats();

#endif