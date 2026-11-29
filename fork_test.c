#include<stdio.h>
#include<stdlib.h>
#include<sys/wait.h>

int main(){

    pid_t pid = fork();
    /*Clone this entire running program right now, and save my identity badge (0 if I am the clone, or the clone's ID number if I am the original) 
    into a variable named pid*/

    if (pid < 0) {
        // Error occurred
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child process block
        printf("Hello from Child! (PID: %d)\n", getpid());
    } 
    else {
        // Parent process block
        wait(NULL); // Wait for the child process to finish
        printf("Hello from Parent! (PID: %d, Child PID: %d)\n", getpid(), pid);
    }
    
    return 0;
}