#include<stdio.h>
#include<unistd.h>
int main()
{
    pid_t pid;  
    pid=fork();
    printf("HELLO,Process! %d\n",pid);
}