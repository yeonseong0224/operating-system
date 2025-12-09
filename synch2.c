#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define NUM_PHILS 5 // 철학자의 수

/* 전역 변수 (공유 자원) */
int running = 1; // 5초 후 종료 플래그

// 철학자의 3가지 상태
enum { THINKING, HUNGRY, EATING } state[NUM_PHILS];

pthread_mutex_t mutex_lock; // '모니터' 역할을 할 단일 뮤텍스
pthread_cond_t cond_vars[NUM_PHILS]; // 각 철학자를 위한 조건 변수

/* 함수 프로토타입 (선언) */
void init();
int leftOf(int i);
int rightOf(int i);
void* philosopher(void* param);
void think(int id);
void eat(int id);
void pickup(int id);
void putdown(int id);
void test(int i);

/**
 * @brief 공유 자원 및 동기화 객체 초기화
 */
void init() {
    int i = 0;
    for (i = 0; i < NUM_PHILS; i++) {
        state[i] = THINKING;
        // 각 철학자의 조건 변수 초기화
        pthread_cond_init(&cond_vars[i], NULL);
    }
    // 뮤텍스 초기화
    pthread_mutex_init(&mutex_lock, NULL);
    // 난수 시드 설정
    srand(time(0));
}

/**
 * @brief i의 왼쪽 철학자 인덱스 반환
 */
int leftOf(int i) {
    return (i + NUM_PHILS - 1) % NUM_PHILS;
}

/**
 * @brief i의 오른쪽 철학자 인덱스 반환
 */
int rightOf(int i) {
    return (i + 1) % NUM_PHILS;
}

/**
 * @brief 생각하는 동작 (랜덤 시간 동안 sleep)
 */
void think(int id) {
    printf("%d: Thinking...\n", id);
    // 10ms ~ 500ms (0.5초)
    usleep((1 + rand() % 50) * 10000); 
}

/**
 * @brief 먹는 동작 (랜덤 시간 동안 sleep)
 */
void eat(int id) {
    printf("%d: Eating...\n", id);
    // 10ms ~ 500ms (0.5초)
    usleep((1 + rand() % 50) * 10000);
}

/**
 * @brief 젓가락을 집는 동작 (동기화)
 */
void pickup(int id) {
    // 1. 임계 구역 진입 (Lock)
    pthread_mutex_lock(&mutex_lock);

    state[id] = HUNGRY;
    
    // 2. 먹을 수 있는지 시도 (test)
    test(id);

    // 3. 먹을 수 없다면 (EATING이 아니라면) 대기
    //    running 플래그는 '우아한 종료'를 위해 체크
    while (state[id] != EATING && running) {
        printf("%d: Waiting to eat...\n", id);
        // 뮤텍스를 임시 반납하고 잠듦
        pthread_cond_wait(&cond_vars[id], &mutex_lock);
    }
    
    // 4. 임계 구역 탈출 (Unlock)
    pthread_mutex_unlock(&mutex_lock);
}

/**
 * @brief 젓가락을 내려놓는 동작 (동기화)
 */
void putdown(int id) {
    // 1. 임계 구역 진입 (Lock)
    pthread_mutex_lock(&mutex_lock);

    state[id] = THINKING;

    // 2. 젓가락을 놨으니, 양쪽 이웃이 먹을 수 있는지 확인
    test(leftOf(id));
    test(rightOf(id));

    // 3. 임계 구역 탈출 (Unlock)
    pthread_mutex_unlock(&mutex_lock);
}

/**
 * @brief i번째 철학자가 먹을 수 있는지 검사하고,
 * 가능하다면 EATING 상태로 바꾸고 깨워주는 함수
 */
void test(int i) {
    // 내가 HUNGRY하고, 양쪽 이웃이 EATING이 아닐 때
    if (state[i] == HUNGRY &&
        state[leftOf(i)] != EATING &&
        state[rightOf(i)] != EATING) 
    {
        // 먹을 수 있음!
        state[i] = EATING;
        // pickup에서 대기 중인 i번째 철학자를 깨움
        pthread_cond_signal(&cond_vars[i]);
    }
}

/**
 * @brief 철학자 스레드가 실행할 메인 루프
 */
void* philosopher(void* param) {
    int id = *((int*)param);
    
    // running 플래그가 0이 되면 종료
    while (running) {
        think(id);

        // '우아한 종료'를 위한 확인
        if (!running) break;

        pickup(id);

        // '우아한 종료'를 위한 확인
        if (!running) break;

        eat(id);
        
        putdown(id);
    }

    printf("%d: 종료합니다.\n", id);
    return NULL;
}

/**
 * @brief 메인 함수
 */
int main() {
    pthread_t tid[NUM_PHILS]; // 스레드 ID 배열
    int ids[NUM_PHILS];       // 각 스레드에 전달할 고유 ID 배열

    // 1. 자원 초기화
    init();

    // 2. 철학자 스레드 생성
    int i = 0;
    for (i = 0; i < NUM_PHILS; i++) {
        ids[i] = i;
        // 각 스레드에 고유한 id값(ids[i]의 주소)을 넘겨줌
        pthread_create(&tid[i], NULL, philosopher, &ids[i]);
    }

    // 3. 5초 동안 실행
    sleep(5);

    // 4. 5초 후 종료 신호
    running = 0;

    // 5. '우아한 종료'를 위한 브로드캐스트
    //    cond_wait에서 자고 있는 모든 스레드를 깨움
    pthread_mutex_lock(&mutex_lock);
    for (i = 0; i < NUM_PHILS; i++) {
        pthread_cond_broadcast(&cond_vars[i]);
    }
    pthread_mutex_unlock(&mutex_lock);

    // 6. 모든 스레드가 종료될 때까지 대기 (join)
    for (i = 0; i < NUM_PHILS; i++) {
        pthread_join(tid[i], NULL);
    }

    printf("\n==== 5초가 지나 프로그램을 종료합니다 ====\n");
    return 0;
}