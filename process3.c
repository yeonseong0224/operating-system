#include <stdio.h>
#include <unistd.h>
#include <wait.h>

int main()
{
    fork();
    fork();
    fork(); // p4가 만들어지고 p5, p6 ~ 생김
    printf("PID: %d\n", getpid()); //이건 걍 내가 넣은 코드 : 확인하고 싶어서
    return 0;
}

// 그러면 2**3개씩 생김
// 한번 fork 했을 때 1번 생김
// 두번 fork 했을 때 p1에 대해서 복사한거 생김

// 만약에 fork 4번함 그러면 process는 2**4이니까 16개 생김