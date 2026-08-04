#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int id;
    id = fork();
    if (id > 0)
    {
        printf("Eu sou o pai\n");
        wait(NULL); // espera a morte de um filho
    }
    else
    {
        if (id == 0)
        {
            printf("Eu sou o filho\n");
        }
        else
            exit(-1); // erro no fork
    }
    return (0);
}
