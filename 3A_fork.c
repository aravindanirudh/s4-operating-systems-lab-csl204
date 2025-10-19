#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>	
void main() {
	int num, a, b;
	pid_t pid = fork();
	if(pid == 0) {
		printf("Child process ID is: %d\n", getpid());
		printf("Parent process ID is: %d\n", getppid());
		printf("Enter a number: ");
		scanf("%d", &num);
		if(num%2 == 0) {
			printf("Number is even\n");
		}
		else {
			printf("Number is odd\n");
		}
	}
	else if (pid > 0) {
		wait(NULL);
		printf("Parent process ID is: %d\n", getpid());
		printf("Enter two numbers: ");
		scanf("%d %d", &a, &b);
		if (a > b) {
			printf("%d is greater\n", a);
		}
		else {
			printf("%d is greater\n", b);
		}
	}
	else {
		printf("Error! Failure!\n");
	}
}
