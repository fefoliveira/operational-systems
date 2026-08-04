#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stddef.h>
#include <unistd.h>

pthread_t tid[5];
pthread_mutex_t barrier_lock;
int disk[1024];

int acquire()
{
    int i;
    pthread_mutex_lock(&barrier_lock);
    i = 0;
    while (i < 1024 && disk[i] == 1)
        i++;
    if (i < 1024)
        disk[i] = 1;
    pthread_mutex_unlock(&barrier_lock);
    return (i);
}

void *thr(void *arg)
{
    int i = (int)(size_t)arg;
    int j, k;

    printf(" EU SOU A THREAD : %d\n", i);
    for (j = 0; j < 10; j++)
    {
        k = acquire();
        if (k < 1024)
            printf("THREAD: %d OBTIVE O BLOCO %d \n", i, k);
    }

    return NULL;
}

int main()
{
    int i;

    for (i = 0; i < 1024; i++) {
        disk[i] = 0;
    }

    pthread_mutex_init(&barrier_lock, NULL);

    for (i = 0; i < 5; i++)
        pthread_create(&tid[i], NULL, thr, (void *)(size_t)i);

    for (i = 0; i < 5; i++)
        pthread_join(tid[i], NULL);

    pthread_mutex_destroy(&barrier_lock);

    printf("FIM DO MAIN\n");

    return 0;
}
