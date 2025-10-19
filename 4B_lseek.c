#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
void main() {
	pid_t id = fork();
	int fd1, fd2;
	char buff[30];
	fd1 = open("f1.txt", O_RDONLY);
	fd2 = creat("f2.txt", 0777);
	if (id<0) {
		printf("Failure\n");
	}
	else if (id==0) {
		printf("Child process\n");
		lseek(fd1, 10, SEEK_SET);
		read(fd1, buff, 10);
		write(1, buff, 10);
		lseek(fd1, 6, SEEK_CUR);
		read(fd1, buff, 5);
		write(1, buff, 5);
	}
	else {
		wait(NULL);
		lseek(fd1, -6, SEEK_END);
		read(fd1, buff, 5);
		write(fd2, buff, 5);
	}
	close(fd1);
	close(fd2);
}

