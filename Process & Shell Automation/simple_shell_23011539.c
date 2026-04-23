#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
if (argc != 3){
printf("Usage %s \"Student Name\" StudentID\n", argv[0]);

return 1;
}

char *Name = argv[1];
char *Id = argv[2];

printf("Running Task Script for Student ID %s...\n",Id);

pid_t pid =fork();

if (pid < 0 ) {
perror("Fork Failed..");
return 1;
}

if (pid ==0 ) {
execl("/bin/bash", "bash","./task_23011539.sh", Name,Id,NULL);
perror("exec Failed..");
}
else{
wait(NULL);
printf("Task Completed Successfully! :)\n");
}
return 0;

}


