#include<stdio.h>
#include<stdbool.h>
#include <string.h>
#include<sys/wait.h>
#include <unistd.h>
#include<stdlib.h>
#include <signal.h>

int main(int argc, char *argv[]){
    int status;
    char input[50];

//bool running = true;


while (1)
{
printf("ryaansec> ");

if(fgets(input, sizeof(input), stdin) ==NULL){ //to solve ctrl+D problem
    return 0;
}

    input[strcspn(input, "\n")] = '\0';

    if(strcmp(input, "exit") == 0){
        return 0;
    }

//char *args[10]; //pointer to character(pointing to a string)
int i = 0; //how many arguments stored
int capacity = 10; //how many pointers you array can currently hold
char *token = strtok(input, " ");
char **args = malloc(capacity * sizeof(char *));
if(args==NULL){
    printf("Memory allocation failed");
    return 1;
}

signal(SIGINT, SIG_IGN);

while (token != NULL)
{
    printf("%s\n", token);
    //*token = &args[i];

    if(capacity==i){
        capacity *= 2;
        char **temp = realloc(args, sizeof(*args) *capacity);
        if(temp==NULL){
            printf("realloc failure");
            free(args);
            return 1;
        }
        else{
            args = temp; //temp contains the address of resized memory block
        }


    }

    args[i] = token;
    i++;
    token = strtok(NULL, " "); //continue from where you remembered
}
    args[i] = NULL;

if (i == 0){
    free(args);
    continue;;
}
if (strcmp(args[0], "cd") == 0){

    if (args[1] == NULL){
        if(chdir(getenv("HOME")) == -1){
            perror("cd");
        }

    }

    else if (chdir(args[1]) == -1) { //-1 means effor, if so then perror 
        perror("cd");
        }
    free(args);
    continue;

}
    pid_t pid = fork();
    if (pid < 0) {
        // Error occurred
        perror("Fork failed");
        continue;;

    } 
    else if (pid == 0) {
        // Child
        //execlp("ls", "ls", "-l", NULL);
        signal(SIGINT, SIG_DFL); //
        execvp(args[0], args);
        perror("execlp"); // Command execution failed; displays the OS error.
        free(args);
        return 1; 
    } 
    else {
        // Parent
        //wait(&status); // Wait for the child process to finish
        waitpid(pid, &status, 0);
        free(args);
        if(WIFEXITED(status)){
            printf("Child exited normally\n");
            printf("Exit code: %d\n", WEXITSTATUS(status)); //Exit code 1 means command reported failure.
        }
        else if(WIFSIGNALED(status)){
            printf("Child was terminated by a signal\n");
        }
        printf("Hello from Parent! (PID: %d, Child PID: %d)\n", getpid(), pid);
    }

    
}

    return 0;
}