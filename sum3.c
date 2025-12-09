#include <stdio.h>
#include <pthread.h>

#define true 1
#define false 0

void* producer(void* param);
void* consumer(void* param);

int sum = 0;
int turn;
int flag[2];

int main()
{
    pthread_t tid1, tid2;

    pthread_create(&tid1, NULL, producer, NULL);
    pthread_create(&tid2, NULL, consumer, NULL);

    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    printf("sum = %d\n", sum);

    return 0;
}

void* producer(void* param)
{
    // consumer와 반복 횟수를 10000으로 통일하거나, 둘 다 100000으로 통일하는 것을 권장합니다.
    for(int k=0; k < 100000; k++) 
    {
        /* entry section */
        flag[0] = true; // producer 진입 선언
        turn = 1;       // consumer에게 양보

        // consumer가 임계 영역에 있고(flag[1]=true), producer가 양보한 상태(turn=1)이면 대기
        while(flag[1] == true && turn == 1) 
        {
            // do nothing (busy waiting)
        }

        /* critical section */
        sum++;

        /* exit section */
        flag[0] = false; // producer 일 완료

        /* remainder section */
    }
    pthread_exit(0);
}

// 두 번째로 제시된 코드로 대체 (반복 횟수는 10000으로 가정)
void* consumer(void* param)
{
    for(int k = 0; k < 10000; k++) // **주의: 반복 횟수가 producer와 다를 수 있습니다.**
    {
        /* entry section */
        flag[1] = true; // consumer 진입 선언
        turn = 0;       // producer에게 양보

        // producer가 임계 영역에 있고(flag[0]=true), consumer가 양보한 상태(turn=0)이면 대기
        while(flag[0] == true && turn == 0)
        {
            // do nothing (busy waiting)
        }

        /* critical section */
        sum--;

        /* exit section */
        flag[1] = false; // consumer 일 완료
    }
    pthread_exit(0);
}