/*
 * Exercicio de Programação em C: Busca Paralela em Array com Múltiplos Processos
 *
 * Objetivo:
 * Implementar um programa que realiza a busca de um número em um array de 1000 posições de forma
 * paralela, utilizando 5 processos filhos para dividir a tarefa.
 *
 * Descrição:
 * Considerando um array de 1000 posições (sem números repetidos), faça um programa para:
 *
 * 1.  Ler um número.
 *
 * 2.  Criar 5 processos filhos (com fork) e esperar que os filhos terminem.
 *
 * 3.  Cada processo filho, procura o número em 200 posições diferentes.
 *
 * 4.  O processo que encontrar o número, deve imprimir a posição do array onde se encontra.
 *     Também deve imprimir o número do processo (1, 2, 3, 4, 5).
 *
 * 5.  Os processos que não encontrarem o número devem imprimir o valor 0.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>

#define ARRAY_SIZE 1000
#define NUM_FORKS 5
#define FORK_GAP 200
#define ELEMENTS_PER_LINE 20

void read_number(int *number)
{
    printf("Digite um numero: ");
    scanf("%d", number);
    printf("\n");
}

void fill_array(int *array)
{
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        array[i] = i;
    };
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

void create_fork(int i, int number, int *array)
{
    int id;
    int start = i * (ARRAY_SIZE / NUM_FORKS);
    int end = (i + 1) * (ARRAY_SIZE / NUM_FORKS) - 1;

    pid_t pid = fork();
    if (pid == 0)
    {
        printf("Processo %d (PID %d) buscando nas posições %d-%d\n",
               i + 1, getpid(), start, end);
        for (int j = start; j <= end; j++)
        {
            if (array[j] == number)
            {
                printf("\n*** ENCONTRADO! ***\n");
                printf("Processo %d encontrou o número %d na posição %d\n\n",
                       i + 1, number, j);
                exit(1);
            }
        }

        printf("Processo %d não encontrou o número %d\n", i + 1, number);
        exit(0);
    }
    else if (pid < 0)
    {

        perror("Erro ao criar processo filho");
        exit(1);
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

    for (int i = 0; i < NUM_FORKS; i++)
    {
        create_fork(i, number, array);
    }
}
