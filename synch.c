#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h> // time() 함수를 위해 추가

#define true 1
#define BUFFER_SIZE 5

/* 전역 변수 (공유 자원) */
int buffer[BUFFER_SIZE];
pthread_mutex_t mutex; // 임계 구역 접근 제어를 위한 뮤텍스
sem_t empty;           // 비어 있는 버퍼 슬롯의 수
sem_t full;            // 채워진 버퍼 슬롯의 수

int in = 0;  // 생산자가 아이템을 넣을 위치
int out = 0; // 소비자가 아이템을 뺄 위치

/**
 * @brief 버퍼에 아이템을 삽입하는 함수 (임계 구역 포함)
 */
void insert_item(int item) {
    // 1. 빈 공간이 생길 때까지 대기
    sem_wait(&empty);
    
    // 2. 임계 구역 진입 (Lock)
    pthread_mutex_lock(&mutex);

    // --- 임계 구역 (Critical Section) ---
    buffer[in] = item;
    in = (in + 1) % BUFFER_SIZE;
    printf("Producer : inserted $%d\n", item);
    // ---------------------------------

    // 3. 임계 구역 탈출 (Unlock)
    pthread_mutex_unlock(&mutex);
    
    // 4. 채워진 공간이 하나 늘었음을 알림
    sem_post(&full);
}

/**
 * @brief 버퍼에서 아이템을 제거하는 함수 (임계 구역 포함)
 */
void remove_item(int* item) {
    // 1. 채워진 공간이 생길 때까지 대기
    sem_wait(&full);
    
    // 2. 임계 구역 진입 (Lock)
    pthread_mutex_lock(&mutex);

    // --- 임계 구역 (Critical Section) ---
    *item = buffer[out];
    out = (out + 1) % BUFFER_SIZE;
    printf("Consumer : removed $%d\n", *item);
    // ---------------------------------

    // 3. 임계 구역 탈출 (Unlock)
    pthread_mutex_unlock(&mutex);
    
    // 4. 빈 공간이 하나 늘었음을 알림
    sem_post(&empty);
}

/**
 * @brief 생산자 스레드가 실행할 함수
 */
void* producer(void* param) {
    int item;
    while (true) {
        // 0.1 ~ 0.5초 대기
        usleep((1 + rand() % 5) * 100000); 
        
        // 1000 ~ 2000 사이의 난수 생성
        item = 1000 + rand() % 1000; 
        
        // 버퍼에 아이템 삽입 (동기화 처리)
        insert_item(item);
    }
}

/**
 * @brief 소비자 스레드가 실행할 함수
 */
void* consumer(void* param) {
    int item;
    while (true) {
        // 0.1 ~ 0.5초 대기
        usleep((1 + rand() % 5) * 100000); 
        
        // 버퍼에서 아이템 제거 (동기화 처리)
        remove_item(&item); 
    }
}

/**
 * @brief 메인 함수
 */
int main() {
    int i = 0;
    int numOfProducers = 1; // 이미지의 설정값
    int numOfConsumers = 1; // 이미지의 설정값
    pthread_t tid;

    // 1. 동기화 객체 초기화
    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE); // empty 세마포어 초기값 = 5
    sem_init(&full, 0, 0);            // full 세마포어 초기값 = 0

    // 난수 시드 설정
    srand(time(0));

    // 2. 생산자 스레드 생성
    for (i = 0; i < numOfProducers; i++) {
        pthread_create(&tid, NULL, producer, NULL);
    }

    // 3. 소비자 스레드 생성
    for (i = 0; i < numOfConsumers; i++) {
        pthread_create(&tid, NULL, consumer, NULL);
    }

    // 메인 스레드가 10초간 대기 (스레드들이 실행되도록)
    sleep(10);
    
    return 0;
}