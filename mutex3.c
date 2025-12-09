#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int sum = 0;  // shared variable
sem_t sem;

void* counter(void* param)
{
    for (int k = 0; k < 10000; k++)
    {
        /* entry section */
        sem_wait(&sem);

        /* critical section */
        sum++;

        /* exit section */
        sem_post(&sem);
    }
    pthread_exit(0);
}

int main()
{
    pthread_t tid[5];
    sem_init(&sem, 0, 1);  // 초기값 1 → binary semaphore (mutex처럼 동작)

    for (int i = 0; i < 5; i++)
    {
        pthread_create(&tid[i], NULL, counter, NULL);
    }
    for (int i = 0; i < 5; i++)
    {
        pthread_join(tid[i], NULL);
    }

    printf("sum = %d\n", sum);  // 기대값: 50000
    sem_destroy(&sem);

    return 0;
}
