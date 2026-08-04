#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Função que será executada pela thread filha
void *funcao_thread()
{
    printf("Eu sou a thread filha\n");
    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t thread_id;
    int resultado;

    // Cria uma nova thread
    resultado = pthread_create(&thread_id, NULL, funcao_thread, NULL);

    if (resultado == 0)
    {
        printf("Eu sou a thread principal (pai)\n");

        // Espera a thread filha terminar (equivalente ao wait())
        pthread_join(thread_id, NULL);

        printf("Thread filha terminou\n");
    }
    else
    {
        fprintf(stderr, "Erro ao criar thread\n");
        exit(-1);
    }

    return 0;
}
