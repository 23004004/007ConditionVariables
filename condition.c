#include "condition.h"

Bridge bridge;

const char* dirName(int dir) {
    return dir == 0 ? "Right" : "Left";
}

void initBridge() {
    bridge.onBridge  = 0;
    bridge.currentDir = -1;
    bridge.totalWait  = 0.0;
    bridge.waitCount  = 0; 
    pthread_mutex_init(&bridge.lock, NULL);
    pthread_cond_init(&bridge.canCross[0], NULL);
    pthread_cond_init(&bridge.canCross[1], NULL);
}


void accessBridge(int studentId, int dir) {
    pthread_mutex_lock(&bridge.lock);

    time_t start = time(NULL);

    while (bridge.onBridge == MAX_ON_BRIDGE ||
          (bridge.onBridge > 0 && bridge.currentDir != dir)) {

        printf("Inge %02d must WAIT (bridge dir: %s, on bridge: %d)\n",
               studentId,
               bridge.currentDir == -1 ? "empty" : dirName(bridge.currentDir),
               bridge.onBridge);

        pthread_cond_wait(&bridge.canCross[dir], &bridge.lock);
    }

    // Ya puede entrar
    double waited = difftime(time(NULL), start);
    bridge.totalWait += waited;
    bridge.waitCount++;

    bridge.onBridge++;
    bridge.currentDir = dir;
    printf("Inge %02d crosses to the %s (on bridge: %d)\n",
           studentId, dirName(dir), bridge.onBridge);

    pthread_mutex_unlock(&bridge.lock);
}

void exitBridge(int studentId) {
    pthread_mutex_lock(&bridge.lock);

    bridge.onBridge--;
    printf("Inge %02d exits bridge (on bridge: %d)\n",
           studentId, bridge.onBridge);

    if (bridge.onBridge == 0) {
        bridge.currentDir = -1;
        // Despierta a todos los que esperan en ambas direcciones
        pthread_cond_broadcast(&bridge.canCross[0]);
        pthread_cond_broadcast(&bridge.canCross[1]);
    } else {
        // Despierta solo a los de la misma dirección
        pthread_cond_signal(&bridge.canCross[bridge.currentDir]);
    }

    pthread_mutex_unlock(&bridge.lock);
}

void printStats() {
    printf("\n");
    if (bridge.waitCount == 0) {
        printf("Nadie tuvo que esperar.\n");
    } else {
        printf("Estudiantes que esperaron: %d\n", bridge.waitCount);
        printf("Tiempo promedio de espera: %.1f segundos\n",
               bridge.totalWait / bridge.waitCount);
    }
}