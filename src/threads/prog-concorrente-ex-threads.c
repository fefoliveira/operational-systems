/*
 * Exercicio de Programacao em C: Busca Paralela em Array com Multiplas Threads
 *
 * Objetivo:
 * Implementar um programa que realiza a busca de um numero em um array de 1000 posicoes de forma
 * paralela, utilizando 5 threads para dividir a tarefa.
 *
 * Descricao:
 * Considerando um array de 1000 posicoes (sem numeros repetidos), faca um programa para:
 *
 * 1.  Ler um numero.
 *
 * 2.  Criar 5 threads (com pthreads) e esperar que as threads terminem.
 *
 * 3.  Cada thread procura o numero em 200 posicoes diferentes.
 *
 * 4.  A thread que encontrar o numero, deve imprimir a posicao do array onde se encontra.
 * Tambem deve imprimir o numero da thread (1, 2, 3, 4, 5).
 *
 * 5.  As threads que nao encontrarem o numero devem imprimir o valor 0.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 1000
#define NUM_THREADS 5
#define ELEMENTS_PER_LINE 20

typedef struct
{
    int id;
    int number;
    int *array;
    int start;
    int end;
} ThreadData;

void read_number(int *number)
{
    printf("Digite um numero: ");
    scanf("%d", number);
}

void fill_array(int *array)
{
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        array[i] = i;
    }
}

void shuffle_array(int *array)
{
    srand(time(NULL));
    for (int i = ARRAY_SIZE - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void print_array(int *array)
{
    printf("Matriz: \n");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%4d ", array[i]);

        if ((i + 1) % ELEMENTS_PER_LINE == 0 || i == ARRAY_SIZE - 1)
        {
            printf("\n");
        }
    }
    printf("\n");
}

void *find_number_in_thread(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    for (int j = data->start; j <= data->end; j++)
    {
        if (data->array[j] == data->number)
        {
            printf("\nThread %d encontrou o numero %d na posicao %d\n",
                   data->id, data->number, j);
            return (void *)1;
        }
    }

    return (void *)0;
}

void create_threads(int number, int *array)
{
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_data[i].id = i + 1;
        thread_data[i].number = number;
        thread_data[i].array = array;
        thread_data[i].start = i * (ARRAY_SIZE / NUM_THREADS);
        thread_data[i].end = (i + 1) * (ARRAY_SIZE / NUM_THREADS) - 1;

        pthread_create(&threads[i], NULL, find_number_in_thread, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }
}

int main(int argc, char *argv[])
{
    int number;
    int array[ARRAY_SIZE];

    fill_array(array);
    shuffle_array(array);
    print_array(array);

    read_number(&number);

    create_threads(number, array);

    return 0;
}
