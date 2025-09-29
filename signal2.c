/* signal2.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t turing_flag = 0;

void handler(int signum)
{
  if (signum == SIGALRM) {
    printf("Hello World!\n");
    turing_flag = 1;
  }
}

int main(int argc, char *argv[])
{
  signal(SIGALRM, handler); // Register handler

  alarm(5); // Start the first alarm

  while (1) {
    // Wait for signal to be delivered
    while (!turing_flag) {
      pause(); // More efficient than sleep(1)
    }

    // After signal handler sets the flag
    printf("Turing was right!\n");

    turing_flag = 0;   // Reset flag for next iteration
    alarm(5);          // Schedule next alarm
  }

  return 0; // Not reached
}
