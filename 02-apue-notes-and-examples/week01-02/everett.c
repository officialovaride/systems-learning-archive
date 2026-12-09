#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

const char *program_name;
void print_usage(FILE *stream, int exit_code);
void hello_world(void);

int main(int argc, char *argv[])
{
	int next_option;
	long int  num_of_words = 0;
	const char *given_word = NULL;
	char *badchar;

	const char* const short_options ="hn:w:";

	const struct option long_options[] = {
		{ "message", 0, NULL, 'h'},
		{ "repeat",  1, NULL, 'n'},
		{ "replace", 1, NULL, 'w'},
		{  NULL,     0,  NULL,  0}
	};

	program_name = argv[0];

	if (argc < 2) {
		hello_world();
	}
	
	/* Process options/arguments */
	do {
		next_option = getopt_long(argc, argv, short_options,
		                           long_options, NULL);
		switch (next_option) {
			
			case 'h':
				hello_world();

			case 'n': {
				num_of_words = strtol(optarg, &badchar, 10);

				if (optarg == badchar || *badchar != '\0')
					print_usage(stderr, EXIT_FAILURE);
			}
				break;

			case 'w':
				given_word = optarg;
				break;
			
			case '?':
				print_usage(stderr, EXIT_FAILURE);
				break;
			
			case -1:
				break;
			
			default:
				abort();
		}
	} while (next_option != -1);

	if (num_of_words != 0) {
		
		fputs("Hello,", stdout);

		if (given_word != NULL) {
			for (int i = 1; i <= num_of_words; i++)
				printf(" %s", given_word);
		} else {
			for (int i = 1; i <= num_of_words; i++)
				fputs(" world", stdout);
		}
		printf("!\n");

		exit(EXIT_SUCCESS);
	}

	if (given_word != NULL) {
		printf("Hello, %s!\n", given_word);
	} else {
		printf("Hello, World!\n");
	}

	exit(EXIT_SUCCESS);
}

void print_usage(FILE *stream, int exit_code)
{
	fprintf(stream, "Usage: %s options [ opt-args...]\n", 
	        program_name);
	fprintf(stream,
	        " -h		Print a short usage message and exit.\n"
		" -n num	Repeat the given word (\"World\", by default"
		                " num times.\n"
		" -w word	Replace \"World\" with the given word.\n");
	
	exit(exit_code);
}

void hello_world(void)
{
	fputs("Hello world!", stdout);
	putchar('\n');

	exit(EXIT_SUCCESS);
}

