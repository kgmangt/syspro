
#include <stdio.h>
#include <unistd.h>
#include <signal.h>


typedef void (*handler_t)(int);

handler_t signal(int signum, handler_t handler)
{
    struct sigaction act, oldact;

    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = SA_RESTART;

    if (sigaction(signum, &act, &oldact) == -1)
        return SIG_ERR;

    return oldact.sa_handler;
}


volatile sig_atomic_t count = 0;
void alarm_handler(int sig)
{
    count++;

    printf("%d second\n", count);

    if (count < 4)
        alarm(1);
    else
        printf("Wake up\n");
}

int main(void)
{
  
    signal(SIGALRM, alarm_handler);


    alarm(1);


    while (count < 4)
        sleep(1);

    return 0;
}

