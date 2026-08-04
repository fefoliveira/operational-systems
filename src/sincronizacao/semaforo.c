// |--------------------------------------------------------------------|
// |       Linux      |        NKE        |          FreeRTOS           |
// |--------------------------------------------------------------------|
// | main()           | start(SCHEDULAR)  | vStartSchedular()           |
// | sleep()          | sleep()/msleep()  | vTaskDelay()                |
// |                  |                   |                             |
// | pthread_create() | taskcreate()      | xTaskCreate()               |
// | pthread_exit()   | taskexit()        | vTaskDelete()               |
// | pthread_join()   | waittid()         | ?                           |
// | getpid()         | getmynumber()     | xTaskGetCUrrentTaskHandle() |
// |                  |                   |                             |
// | sem_init()       | seminit()         | xSemaphoreCreateBinary()    |
// | sem_wait()       | semwait()         | xSemaphoreTake()            |
// | sem_post()       | sempost()         | xSemaphoreGive()            |
// |--------------------------------------------------------------------|

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUMBER 1000000

int value = 0;
pthread_t tid1, tid2;
sem_t s0;

void *thread1()
{
    for (int i = 0; i < NUMBER; i++)
    {
        // a thread tenta adquirir o recurso protegido pelo semaforo
        // (ou seja, usar a sessao critica) e, se o contador for > 0,
        // o decrementa para 0 e a thread obtem acesso a secao critica,
        // mas se o contador for < 0, a thread eh bloqueada e entra na fila.
        sem_wait(&s0); // P(mutex)

        value += 5; // a tal da secao critica (acesso compartilhado da var global)

        // Assim que a thread terminou de executar a sessao critica,
        // o contador do semaforo eh incrementado e o acesso ao recurso
        // protegido pelo semaforo (que nesse caso, eh a sessao critica,
        // vulgo a var gloabal) eh liberado.
        // Apos o incremento, eh verificado se o contador eh < 0 e, caso
        // seja, isso significa que existem threads na fila esperando pelo
        // recurso.
        // Se haviam threads bloquadas (onde um sem_wait foi executado),
        // o sem_post remove uma delas da fila de espera, acordando-a
        // e fazendo ela ter acesso ao recurso.
        // A decisao de qual thread da fila vai ser acordada eh tomada
        // por um algoritmo interno da funcao sem_post (FIFO, prioridade, etc.).
        sem_post(&s0); // V(mutex)
    }
    return NULL;
}

void *thread2()
{
    for (int i = 0; i < NUMBER; i++)
    {
        sem_wait(&s0); // P(mutex)

        value += 2; // sessao critica (recurso protegido pelo semaforo)

        sem_post(&s0); // V(mutex)
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    // sem_init(
    //     &s0 ==  iniciar o semaforo s0,
    //     0   ==  somente threads do mesmo processo podem acessar esse semaforo.
    //     1   ==  variavel que define como o semaforo vai funcionar
    //     ├──  0   ==  ja inicia bloqueado, entao realmente so serve pra sincronizar threads (fica travado esperando dentro da thread ate que alguem chame o sem_post());
    //     ├──  1   ==  valor inicial do sem (1 == semaforo binario (fingindo ser um mutex));
    //     └──  >1  ==  garante varias "vagas" para o uso do recurso.
    // )
    sem_init(&s0, 0, 1);

    pthread_create(&tid1, NULL, thread1, NULL);
    pthread_create(&tid2, NULL, thread2, NULL);

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    printf("Value: %d\n", value);

    return 0;
}
