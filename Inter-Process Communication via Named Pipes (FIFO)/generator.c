#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

#define FIFO_PATH "/tmp/log_pipe"

int main() {
    mkfifo(FIFO_PATH, 0666);

    printf("[generator] Opening pipe for writing...\n");

    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    printf("[generator] Connected. Sending messages...\n");




    const char *tags[]     = {"CRITICAL", "INFO", "DEBUG", "WARNING", "CRITICAL"};


    const char *messages[] = {
        "Memory utilization above 95%",
        "System initialization started",
        "Function 'init_stack' returned 0",
        "CPU Temperature high (75C)",
        "Kernel Panic: Null pointer dereference"
    };



    srand(time(NULL));
    int count = sizeof(tags) / sizeof(tags[0]);


    for (int i = 0; i < 20; i++) {
        int idx = rand() % count;
        time_t ts = time(NULL);


        char msg[256];
        snprintf(msg, sizeof(msg), "%s: %ld - %s\n", tags[idx], ts, messages[idx]);

        write(fd, msg, strlen(msg));
        printf("[generator] Sent: %s", msg);
        sleep(1);
    }


    close(fd);

    printf("[generator] Done.\n");

    return 0;

}
