/* timer.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

volatile sig_atomic_t alarm_count = 0;
time_t start_time;

void alarm_handler(int signum)
{
  if (signum == SIGALRM) {
    printf("Hello World!\n");
    alarm_count++;
    alarm(1); // Schedule next alarm in 1 second
  }
}

void sigint_handler(int signum)
{
  if (signum == SIGINT) {
    time_t end_time = time(NULL);
    double elapsed = difftime(end_time, start_time);

    printf("\nProgram ran for %.0f seconds.\n", elapsed);
    printf("Number of alarms: %d\n", alarm_count);
    exit(0); // Cleanly exit the program
  }
}

int main(int argc, char *argv[])
{
  // Record start time
  start_time = time(NULL);

  // Register signal handlers
  signal(SIGALRM, alarm_handler);
  signal(SIGINT, sigint_handler);

  // Start first alarm
  alarm(1);

  // Run forever
  while (1) {
    pause(); // Wait for signal
  }

  return 0; // Never reached
}
