#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid;
    int status;

    printf("Parent Process Running (PID: %d)\n", getpid());

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        printf("Child Process Created  (PID: %d, Parent PID: %d)\n", getpid(), getppid());
        printf("Child executing '/bin/uname -a' via execv()...\n");
        char *cmd_args[] = {"/bin/uname", "-a", NULL};
        execv(cmd_args[0], cmd_args);
        perror("execv failed");
        exit(EXIT_FAILURE);
    } else {
        printf("Parent waiting for child process (PID: %d)...\n", pid);
        wait(&status);
        if (WIFEXITED(status)) {
            printf("Child completed with exit status: %d\n", WEXITSTATUS(status));
        }
        printf("Parent Process Finished (PID: %d)\n", getpid());
    }

    return EXIT_SUCCESS;
}
