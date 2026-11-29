#include<stdio.h>
#include<stdbool.h>
#include <string.h>
#include<sys/wait.h>

int main(){
    char input[50];

bool running = true;

while (running)
{
printf("ryaansec> ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if(strcmp(input, "exit") == 0){
        return 0;
    }
    pid_t pid = fork();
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

    
}

    return 0;
}