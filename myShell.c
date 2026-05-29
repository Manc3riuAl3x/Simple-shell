#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    setbuf(stdout, NULL);

    char input[1024];

    while(1) {
        printf("$ ");

        if(fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if(strlen(input) == 0) continue;

        if(strcmp(input, "exit") == 0) {
            break;
        } else if(strncmp(input, "echo ", 5) == 0) {
            printf("%s\n", input + 5);
        } else if(strncmp(input, "type ", 5) == 0) {
            char *cmd = input + 5;
            if(strcmp(cmd, "echo") == 0 || strcmp(cmd, "exit") == 0 || strcmp(cmd, "type") == 0) {
                printf("%s is a shell builtin\n", cmd);
            } else {
                printf("%s: not found\n", cmd);
            }
        } else if(strncmp(input, "cd ", 3) == 0) {
            char *path = input + 3;
            if(chdir(path) != 0) {
                printf("cd: %s: No such file or directory\n", path);
            }
        } else {
            char *args[100];
            int i = 0;
            args[i] = strtok(input, " ");
            while(args[i] != NULL) {
                i++;
                args[i] = strtok(NULL, " ");
            }

            pid_t pid = fork();
            if(pid == 0) {
                execvp(args[0], args);
                printf("%s: command not found\n", args[0]);
                exit(1);
            } else {
                wait(NULL);
            }
        }
    }

    return 0;
}