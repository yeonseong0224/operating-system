#include<stdio.h>
#include<unistd.h>
#include<wait.h>
int main()
{
    pid_t pid, pid1;
    pid=fork();
    if(pid==0){ //child process
        pid1=getpid();
    printf("child:pid=%d\n",pid);
    printf("child:pid1=%d\n",pid1);
}
else if(pid>0){
    wait(NULL);
    pid1=getpid();
    printf("parent:pid=%d\n",pid); //child pid
    printf("parent:pid1=%d\n",pid1); //parent pid
}
return 0;
}

// 자식 프로젝트가 7343아면 그대로 찍힘
// pid1dms 7342로 찍힘
// pid는 return 되는 아이디