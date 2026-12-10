#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
	FILE *fp;
	char *sptr;
	char *sterm;
	char *line = NULL;
	size_t size = 0;
	ssize_t nread;
	int i;

	if (argc < 2) {
		fprintf(stdout, "wgrep: searchterm [file ...]\n");
		exit(EXIT_FAILURE);
	}

	if (argc == 2) {
		while ((nread = getline(&line, &size, stdin)) != -1) {
			if ((sptr = strstr(line, argv[1])) != NULL) {
				fputs(line, stdout);
			}
		}
		free(line);
		exit(EXIT_SUCCESS);
	}
	
	sterm = argv[1];
	for (i = 2; i < argc; i++) {
		if ((fp = fopen(argv[i], "r")) == NULL) {
			printf("wgrep: cannot open file\n");
			exit(EXIT_FAILURE);
		}

		while ((nread = getline(&line, &size, fp)) != -1) {
			if ((sptr = strstr(line, sterm)) != NULL) {
				fputs(line, stdout);
			}
		}

		if ((fclose(fp)) != 0)
			printf("Error closing file %s\n", argv[i]);
	}

	free(line);
	exit(EXIT_SUCCESS);
}

	
