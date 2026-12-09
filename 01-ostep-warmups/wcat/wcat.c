#include <stdio.h>
#include <stdlib.h>

#define STLEN 100

int main(int argc, char *argv[])
{
	FILE	*fp;
	int	i, ch;
	char	words[STLEN];

	if (argc < 2) {
		exit(0);
	}
	
	for (i = 1; i < argc; i++) {
		if ((fp = fopen(argv[i], "r")) == NULL) {
			printf("wcat: cannot open file\n");
			exit(1);
		}

		while ((fgets(words, sizeof (words), fp)) != NULL) {
			printf("%s", words);
		}

		if (fclose(fp) != 0)
			printf("Error closing file %s\n", argv[i]);

	}

	return (0);
}
