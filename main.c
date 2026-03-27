#include "condition.h"


void* studentThread(void* arg);

int main() {
    initBridge();

    srand(time(NULL));

    pthread_t threads[NUM_STUDENTS];

    for (int i = 0; i < NUM_STUDENTS; i++) {
        StudentArgs* s = malloc(sizeof(StudentArgs));
        s->id = i + 1;
        s->direction = rand() % 2;

        pthread_create(&threads[i], NULL, studentThread, s);
    }

    for (int i = 0; i < NUM_STUDENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    printStats();

    return 0;
}


void* studentThread(void* arg) {
    StudentArgs* s = (StudentArgs*) arg;

    sleep(rand() % 6); // espera 0-5s antes de llegar al puente

    printf("Inge %02d arrives wanting to go %s\n",
           s->id, s->direction == 0 ? "Right" : "Left");

    accessBridge(s->id, s->direction);

    sleep((rand() % 3) + 1); // tarda 1-3s cruzando

    exitBridge(s->id);

    free(s);
    return NULL;
}