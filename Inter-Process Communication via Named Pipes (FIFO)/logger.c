#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/log_pipe"
#define LOG_FILE  "audit.log"

int main() {

    mkfifo(FIFO_PATH, 0666);

    printf("[logger] Waiting for generator...\n");


    int fd = open(FIFO_PATH, O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    printf("[logger] Connected. Filtering messages...\n");



    FILE *log = fopen(LOG_FILE, "w");
    if (!log) {

        perror("fopen");

        close(fd);

        exit(1);
    }


    char buf[256];
    int bytes;

    // Read line by line
    char line[256];
    int  pos = 0;


    while ((bytes = read(fd, buf, 1)) > 0) {

        char c = buf[0];

        if (pos < 255) line[pos++] = c;

        if (c == '\n') {
            line[pos] = '\0';
            pos = 0;

            // Filter: CRITICAL messages Only
            if (strncmp(line, "CRITICAL:", 9) == 0) {
                fputs(line, log);
                fflush(log);
                printf("[logger] Saved: %s", line);
            }
		 else {
                printf("[logger] Skipped: %s", line);
            }
        }
    }

    fclose(log);

    close(fd);

    printf("[logger] Done. Check audit.log\n");

    return 0;

}
