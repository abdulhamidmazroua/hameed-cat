#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>

#include "parse.h"

int main(int argc, char **argv){
	// open the file and read from it
	if (argc < 2) {
        printf("Usage: %s -[bs] <filename>\n", argv[0]);
        return 1;
    }

	int opt;
	bool numbered_flag = false;
	bool squeeze_flag = false;
	while((opt = getopt(argc, argv, "bs")) != -1) {
		switch(opt) {
			case 'b':
				printf("Option -b for numbering the non-empty lines is activated\n");
				numbered_flag = true;
				break;
			case 's':
				printf("Option -s for squeezing the consecutive empty lines is activated\n");
				squeeze_flag = true;
				break;
			case '?':
				fprintf(stderr, "Unknown option -%c\n", optopt);
				return 1;
		}

	}

	FILE* file = fopen(argv[optind], "r");
	if (file == NULL) {
		printf("Error: Cannot open file '%s'\n", argv[1]);
		return 1;
	}

	// read the bytes line by line
	char *line = NULL;
	size_t len = 0;
	ssize_t bytes_read;
	int line_number = 1;
	bool isPrevEmpty = false;

	while ((bytes_read = getline(&line, &len, file)) != -1) {
		if (bytes_read == 1 && line[0] == '\n') {
			if (!squeeze_flag) {
				printf("%s", line);  // line already contains newline
			}else if (squeeze_flag && !isPrevEmpty) {
				printf("%s", line);  // line already contains newline
				isPrevEmpty = true;
			} else {
				isPrevEmpty = true;
			}
		} else {
			if (numbered_flag) {
				printf("\t%d  %s", line_number++, line);  // line already contains newline
				isPrevEmpty = false;
			} else {
				printf("\t%s", line);  // line already contains newline
				isPrevEmpty = false;
			}
		}
	}
	
	printf("\nEnd of the file\n");
	
	// Clean up
	free(line);
	fclose(file);
	return 0;
}
