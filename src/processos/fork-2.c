#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define NFORKS 3000

void printId(int id)
{
    printf("Olá, eu sou o processo %d (PID: %d, PAI: %d)\n",
           id, getpid(), getppid());
    exit(0); // equivalente ao pthread_exit(NULL), simplesmente encerra o processo
}

int main(int argc, char *argv[])
{
    pid_t pids[NFORKS];

    for (int i = 0; i < NFORKS; i++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            printf("Erro na criação do processo %d\n", i);
            exit(-1);
        }
        else if (pid == 0)
        {
            // codigo do filho - chama a função
            printId(i);
        }
        else
        {
            // Código do PAI - armazena o PID
            pids[i] = pid;
        }
    }

    // pai espera todos os filhos terminarem, ou seja, apenas o pai efetua o return da main()
    // ja que o exit em cada uma das chamadas de printId() ja efetuou o exit(0)
    for (int i = 0; i < NFORKS; i++)
    {
        int status;
        wait(&status); // equivalente ao pthread_join
    }

    return 0;
}
