#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

// Function to split input into arguments
void parse_input(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " \t\n\r");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i] = token;
        i++;
        token = strtok(NULL, " \t\n\r");
    }
    args[i] = NULL;
}

// Built-in cd command
int execute_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "minishell: cd missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("minishell: cd");
        }
    }
    return 1;
}

// Execute external commands
int execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("minishell");
            exit(EXIT_FAILURE);
        }
    } else if (pid < 0) {
        // Fork failed
        perror("minishell: fork");
    } else {
        // Parent process
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
    return 1;
}

// Main shell loop
void shell_loop() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];
    int status = 1;

    while (status) {
        printf("minishell> ");
        fflush(stdout);

        // Read input
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            break; // EOF (Ctrl+D)
        }

        // Parse input
        parse_input(input, args);

        // Skip empty lines
        if (args[0] == NULL) {
            continue;
        }

        // Check for exit command
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        // Check for built-in cd command
        if (strcmp(args[0], "cd") == 0) {
            execute_cd(args);
            continue;
        }

        // Execute external command
        status = execute_command(args);
    }
}

int main() {
    printf("Welcome to Mini Shell!\n");
    printf("Type 'exit' to quit.\n");
    
    shell_loop();
    
    printf("Goodbye!\n");
    return 0;
}
