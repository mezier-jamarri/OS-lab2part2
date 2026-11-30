/* timer.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

volatile sig_atomic_t alarm_fired = 0;
volatile sig_atomic_t alarm_count = 0;
time_t start_time;

void alarm_handler(int signum)
{ // SIGALRM handler
  alarm_count++;
  alarm_fired = 1;
}

void sigint_handler(int signum)
{ // SIGINT (CTRL-C) handler
  time_t elapsed = time(NULL) - start_time;
  printf("\nTotal alarms: %d\n", alarm_count);
  printf("Total execution time: %ld seconds\n", (long)elapsed);
  fflush(stdout);
  exit(0);
}

int main(int argc, char * argv[])
{
  start_time = time(NULL);

  signal(SIGALRM, alarm_handler); // register handler for SIGALRM
  signal(SIGINT, sigint_handler); // register handler for SIGINT

  while (1) {
    alarm_fired = 0;
    alarm(1); // Schedule a SIGALRM for 1 second
    while (!alarm_fired); // busy wait for signal to be delivered
  }

  return 0;
}