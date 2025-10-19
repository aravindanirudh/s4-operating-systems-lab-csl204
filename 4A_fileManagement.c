#include <fcntl.h>
#include <unistd.h>
void main() {
	int fd1, fd2, n;
	char ar[20];
	fd1 = open("t1.txt", O_RDONLY);
	fd2 = creat("t2.txt", 0777);
	n = read(fd1, ar, 20);
	write(fd2, ar, n);
	close(fd1);
	close(fd2);
}
