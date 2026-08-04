/*
Exercício 1: Contador compartilhado seguro.

Objetivo: Usar um pthread_mutex_t para proteger uma variavel global incrementada por varias threads.

Descricao:
    - Crie uma variavel global int contador = 0;
    - Crie 5 threads, cada uma incrementando o contador 100.000 vezes;
    - Use pthread_mutex_lock() e pthread_mutex_unlock() para evitar condicoes de corrida;
    - Ao final, mostre o valor esperado (500.000).
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N_THREADS 5
#define N_ADDS 100000

int counter = 0;
pthread_mutex_t mutex;

/*  => Observacao:
-   A diferenca de um Mutex e um Semaforo Binario, eh que no Mutex, somente a Thread "dona" que o
adquire (lock) pode desbloquea-lo (unlock). Ja o semaforo nao utiliza esse conceito de "propriedade"...
-   Uma thread pode executar o "wait()" para bloquear um valor X, e qualquer outra thread pode executar o
"post()" para desbloquear o valor X.
-   O Semáforo é mais usado para sincronizar tarefas (ex.: "espere até que eu termine esta ação") do que
para proteger um recurso (que é justamente o que o Mutex visa fazer).
-   Não confundir o Mutex com um Semáforo Binário (inicializado em zero). Ambos fazem basicamente a mesma
coisa, porém o Mutex possí necessarimente a feature de propriedade, o que não existe no semáforo binário.
-   Na prática, usar o Mutex para proteger um recurso concorrido, ao invés do Semáforo Binário, te dá o
recurso extra de garantir que outra thread não vai liberar um recurso que não "é dela" (ownership).
*/

/*
Termos importantes para se saber:
├── Condição de Corrida (Race Condition): ocorre quando o resultado da execução de um programa depende da
│    ordem ou timing não controlados em que múltiplos threads acessam e modificam um dado compartilhado.
│    ├── Você não sabe qual thread terminará primeiro, e essa incerteza leva à inconsistência dos dados.
│    └── A Condição de Corrida é o problema que mecanismos como Mutex e Semáforo tentam resolver.
│
└── Deadlock (Impasse): é uma situação em que dois ou mais threads (ou processos) estão em um estado de
    espera perpétua porque cada um está esperando por um recurso que está sendo retido pelo outro thread.
*/

void *adder()
{
    for (int i = 0; i < N_ADDS; i++)
    {
        pthread_mutex_lock(&mutex);
        counter++;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main()
{
    pthread_t threads[N_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < N_THREADS; i++)
    {
        int status = pthread_create(&threads[i], NULL, adder, NULL);
        if (status != 0)
        {
            printf("Erro na criacao da thread %d", i);
            exit(-1);
        }
    }

    for (int i = 0; i < N_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Value: %d\n", counter);
    return 0;
}
