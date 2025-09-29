/* hello_signal.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t turing_flag = 0;

void handler(int signum)
{ //signal handler
  if (signum == SIGINT) {
    printf("Hello World!\n");
    turing_flag = 1;
  }
}

int main(int argc, char * argv[])
{
  signal(SIGALRM,handler); //register handler to handle SIGALRM
  alarm(5); //Schedule a SIGALRM for 5 seconds

  while(!turing_flag) { //busy wait for signal to be delivered
    sleep(1);
  }

  printf("Turing was right!\n");
  return 0; //never reached
}
