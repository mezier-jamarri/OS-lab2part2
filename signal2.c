/* signal2.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t alarm_fired = 0;

void handler(int signum)
{ // signal handler
  printf("Hello World!\n");
  fflush(stdout);
  alarm_fired = 1;
}

int main(int argc, char * argv[])
{
  signal(SIGALRM, handler); // register handler to handle SIGALRM

  while (1) {
    alarm_fired = 0;
    alarm(5); // Schedule a SIGALRM for 5 seconds
    while (!alarm_fired); // busy wait for signal to be delivered
    printf("Turing was right!\n");
    fflush(stdout);
  }

  return 0;
}