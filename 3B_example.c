#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
void main() {
	printf("In example.c\n");
	printf("PID is %d\n", getpid());
	char *argv[] = {"./ex1", "./ex2", NULL};
	execv(argv[0], argv);
		printf("Helllooo\n");
}
