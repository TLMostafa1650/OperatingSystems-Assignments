#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


   // Function to run a system command in a child process

void run_command(const char *header, char *const args[]) {
    pid_t pid;
    int status;

    // Parent prints a header before executing the command

    printf("\n=== %s ===\n", header);
    fflush(stdout);

    // Create a new child process

    pid = fork();

    if (pid < 0) {
        perror("fork failed!!");
        exit(EXIT_FAILURE);

    } else if (pid == 0) {
     //-- CHILD PROCESS --
     // Replace the child process with the system command

        execvp(args[0], args);

     // If execvp returns, it means it failed

        perror("execvp failed!!");
        exit(EXIT_FAILURE);

    } else {
        // -- PARENT --
        // Wait for the child process to finish execution
        if (waitpid(pid, &status, 0) == -1) {
            perror("waitpid failed!!");
            exit(EXIT_FAILURE);
        }


        // Check how the child process terminated

        if (WIFEXITED(status)) {
            int exit_code = WEXITSTATUS(status);
            if (exit_code != 0) {
                fprintf(stderr, "Child Has Exited With Error Code %d\n", exit_code);
            }
        } else if (WIFSIGNALED(status)) {
            fprintf(stderr, "Child Has Been Killed By Signal %d\n", WTERMSIG(status));
        }
    }
}

int main(void) {
    char *name[]     = {"uname", "-a", NULL};
    char *uptime[]   = {"uptime", NULL};
    char *df[]       = {"df", "-h", NULL};
    char *cmd_free[] = {"free", "-h", NULL};


    // printing info..

    printf("========================================\n");
    printf("       SYSTEM INFORMATION SNAPSHOT      \n");
    printf("========================================\n");

    // Run each command in a separate child process

    run_command("KERNEL VERSION", name);
    run_command("SYSTEM UPTIME",  uptime);
    run_command("DISK USAGE",     df);
    run_command("MEMORY USAGE",   cmd_free);


    // Final message after all child processes finishes

    printf("\n========================================\n");
    printf("   All system snapshot processes done.  \n");
    printf("========================================\n");

    return EXIT_SUCCESS;
}
