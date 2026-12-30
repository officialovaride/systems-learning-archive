/*
 * File Descriptors Warmup Exericise
 */
#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
	printf("STDIN_FILENO = %d\n", STDIN_FILENO);
	printf("STDOUT_FILENO = %d\n", STDOUT_FILENO);
	printf("STDERR_FILENO = %d\n", STDERR_FILENO);
	
	printf("stdin = %d\n", fileno(stdin));
	printf("stdout = %d\n", fileno(stdout));
	printf("stderr = %d\n", fileno(stderr));

	char *in_file = argv[1];
	int fd;

	if ((fd = open(in_file, O_RDONLY)) == -1) {
		perror("open");
		fputs("provide argument\n", stderr);
		exit(EXIT_FAILURE);
	}

	printf("in_file descriptor = %d\n", fd);

	FILE *fp;
	if ((fp = fopen(in_file, "r")) == NULL) {
		perror("fopen");
		exit (EXIT_FAILURE);
	}

	/*	fp = fopen(in_file, "r");
	fp = fopen(in_file, "r");
	fp = fopen(in_file, "r"); */

	/* file descriptors increase as more files are opened */
	
	printf("fp descriptor = %d\n", fileno(fp));
	return (EXIT_SUCCESS);
}
