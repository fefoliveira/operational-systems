#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NTHREADS 10

void *printId(void *tid)
{
    printf("Olá, eu sou a thread %ld\n", (long)tid);
    pthread_exit(NULL); // mata a thread, e apenas ela, diferentemente do exit(0) para forks, que mata o processo inteiro
}

int main(int argc, char *argv[])
{
    pthread_t threads[NTHREADS];

    for (int i = 0; i < NTHREADS; i++)
    {
        // pthread_create(identificador, atributos especiais (?), funcao que vai rodar, addr dos parametros pra funcao):
        int status = pthread_create(&threads[i], NULL, printId, (void *)(long)i);
        if (status != 0)
        {
            printf("Erro na criação da thread %d", i);
            exit(-1);
        }
    } // nesse momento, ja vao existir 10 threads rodando paralelamente

    for (int i = 0; i < NTHREADS; i++)
    {
        // pthread_join(identificador da thread, valor de retorno da thread)
        pthread_join(threads[i], NULL); // serve para esperar que cada thread seja concluida
    }

    return 0;
    // sem o pthread_join, talvez todas as threads sejam concluidas antes do codigo "chegar ao return 0"
    // porem, se as threads forem lentas, nao ha seguridade de que elas sejam finalizadas antes do main
    // e e dai que surge a necessidade do pthread_join(), tal qual o wait() para forks
}
