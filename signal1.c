/* signal1.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t turing_flag = 0;

void handler(int signum)
{
  if (signum == SIGALRM) {
    printf("Hello World!\n");
    turing_flag = 1; // Set the flag to break the loop in main
  }
}

int main(int argc, char *argv[])
{
  signal(SIGALRM, handler); // Register handler for SIGALRM
  alarm(5); // Schedule SIGALRM after 5 seconds

  while (!turing_flag) {
    pause(); // Better than busy-waiting with sleep(1)
  }

  printf("Turing was right!\n");
  return 0;
}
