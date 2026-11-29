#include<stdio.h>
#include<stdbool.h>
#include <string.h>
#include<sys/wait.h>
#include <unistd.h>
#include<stdlib.h>

int main(int argc, char *argv[]){
    char input[50];

//bool running = true;


while (1)
{
printf("ryaansec> ");

    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if(strcmp(input, "exit") == 0){
        return 0;
    }

char *args[10];
int i = 0;
char *token = strtok(input, " ");

while (token != NULL)
{
    printf("%s\n", token);
    //*token = &args[i];
    args[i] = token;
    i++;
    token = strtok(NULL, " "); //continue from where you remembered
}
    args[i] = NULL;

if (i == 0){
    continue;;
}
if (strcmp(args[0], "cd") == 0){

    if (args[1] == NULL){
        chdir(getenv("HOME"));
    }

    else if (chdir(args[1]) == -1) { //-1 means effor, if so then perror 
        perror("cd");
        }
    continue;

}
    pid_t pid = fork();
    if (pid < 0) {
        // Error occurred
        perror("Fork failed");
        exit(1);

    } 
    else if (pid == 0) {
        // Child
        //execlp("ls", "ls", "-l", NULL);
        execvp(args[0], args);
        perror("execlp");
        return 0;
    } 
    else {
        // Parent
        wait(NULL); // Wait for the child process to finish
        printf("Hello from Parent! (PID: %d, Child PID: %d)\n", getpid(), pid);
    }

    
}

    return 0;
}