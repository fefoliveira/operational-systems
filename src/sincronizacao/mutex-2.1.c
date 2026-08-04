/*
Exercício 2: Produção e consumo com mutex.

Objetivo: Simular um buffer compartilhado com controle de acesso via mutex;

Descrição:
    - Use um vetor de 10 posições como buffer;
    - Uma thread produtora adiciona números de 1 a 100;
    - Uma thread consumidora remove e imprime os números;
    - Use pthread_mutex para garantir acesso exclusivo ao buffer;
    - Use usleep() para criar pequenas pausas (simulando tempo de produção e consumo).
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define MAX_ITEMS 100

int buffer[BUFFER_SIZE] = {0};
int in = 0;
int out = 0;

pthread_mutex_t mutex;
sem_t vazio;
sem_t cheio;

void *add()
{
    for (int item_produzido = 1; item_produzido <= MAX_ITEMS; item_produzido++)
    {
        sem_wait(&vazio);

        pthread_mutex_lock(&mutex);

        buffer[in] = item_produzido;
        printf("Produtor: Adicionou %d na posição %d\n", item_produzido, in);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);

        sem_post(&cheio);

        usleep(10000);
    }
    return NULL;
}

void *print()
{
    int item_consumido;
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        sem_wait(&cheio);

        pthread_mutex_lock(&mutex);

        item_consumido = buffer[out];
        buffer[out] = 0;
        printf("Consumidor: Removeu %d da posição %d\n", item_consumido, out);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);

        sem_post(&vazio);

        usleep(50000);
    }
    return NULL;
}

int main()
{
    pthread_t produtora, consumidora;

    pthread_mutex_init(&mutex, NULL);

    sem_init(&vazio, 0, BUFFER_SIZE);
    sem_init(&cheio, 0, 0);

    pthread_create(&produtora, NULL, add, NULL);
    pthread_create(&consumidora, NULL, print, NULL);

    pthread_join(produtora, NULL);
    pthread_join(consumidora, NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&vazio);
    sem_destroy(&cheio);

    return 0;
}
