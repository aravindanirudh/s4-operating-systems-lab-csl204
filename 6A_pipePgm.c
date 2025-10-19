#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>	
void main() {
	int fd1[2], fd2[2], n, m;
	char buff[100] = "hi", buf[20] = "hello";
	pid_t p;
	pipe(fd1);
	pipe(fd2);
	p = fork();
	if(p > 0) {
		write(fd1[1], buff, sizeof(buff));
		wait(NULL);
		m = read(fd2[0], buf, sizeof(buf));
		printf("Message from child is: \n");
		write(1, buf, m);
		printf("\n");
	}
	if (p == 0) {
		n = read(fd1[0], buff, sizeof(buff));
		printf("Message from parent is: \n");
		write(1, buff, n);
		printf("\n");
		write(fd2[1], buf, sizeof(buf));
	}
	
}
