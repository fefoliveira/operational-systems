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

int buffer[BUFFER_SIZE] = {0};
int in = 0;  // Próxima posição de inserção (Produtor)
int out = 0; // Próxima posição de remoção (Consumidor)

pthread_mutex_t mutex;
sem_t vazio; // Conta slots vazios (Contagem)
sem_t cheio; // Conta slots cheios (Contagem)

void *add()
{
    sem_wait(&vazio);

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        buffer[i] = 9;
    }
    pthread_mutex_unlock(&mutex);

    sem_post(&cheio);

    usleep(500000);
    return NULL;
}

void *print()
{
    sem_wait(&cheio);

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        printf("[%d]", buffer[i]);
        buffer[i] = 0;
    }
    printf("\n");
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        printf("[%d]", buffer[i]);
    }
    printf("\n");
    pthread_mutex_unlock(&mutex);

    sem_post(&vazio);

    usleep(500000);
    return NULL;
}

int main()
{
    pthread_t produtora, consumidora;

    pthread_mutex_init(&mutex, NULL);

    sem_init(&vazio, 0, BUFFER_SIZE); // Semáforo Vazio: Inicia em 10 (10 vagas disponíveis)
    sem_init(&cheio, 0, 0);           // Semáforo Cheio: Inicia em 0 (0 itens disponíveis)

    pthread_create(&produtora, NULL, add, NULL);
    pthread_create(&consumidora, NULL, print, NULL);

    pthread_join(produtora, NULL);
    pthread_join(consumidora, NULL);

    return 0;
}
