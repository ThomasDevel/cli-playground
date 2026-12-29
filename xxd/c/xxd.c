#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *input_file;
	const char *cols;
	int len;
} Options;

bool parse_length(const char *str, Options *options);
bool parse_args(int argc, char *argv[], Options *options);

int main(int argc, char *argv[])
{
	Options options = {0};
    if (!parse_args(argc, argv, &options)) {
        return EXIT_FAILURE;
    }

	// for (int i = 1; i < argc; i++)
	// {
	// 	if(argv[i][0] == '-')
	// 	{
	// 		char *flag = argv[i];
	// 		if(i + 1 < argc && argv[i + 1][0] != '-') 
	// 		{
	// 			printf("Flag: %-15s | Value: %s\n", flag, argv[i +1]);
	// 		}
				
	// 	}
		
	// }

	printf("Flag: -c | -cols - Value: %s\n", options.cols);
	printf("Flag: -l | -len - Value: %d\n", options.len);

	return EXIT_SUCCESS;
}
	
bool parse_args(int argc, char *argv[], Options *options)
{
	for( int i = 1; i < argc; i++)
	{
		if(strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "-cols") == 0)
		{
			options->cols = argv[++i];
		}
		if(strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "-len") == 0)
		{
			if(!parse_length(argv[++i], options))
			{
				return false;
			}
		}
	}

	return true;
}

bool parse_length(const char *str, Options *options)
{
	if(str == NULL || *str == '\0' || strcmp(str, " ") == 0)
	{
		return false;
	}

	char *end = NULL;
	errno = 0;

	long val = strtol(str, &end, 10);
    if (end == str || *end != '\0') {
        fprintf(stderr, "Error: '%s' is not a valid integer.\n", str);
        return false;
    }
	if ((errno == ERANGE && (val == LONG_MAX || val == LONG_MIN)) ||
        val > INT_MAX || val < INT_MIN) {
        fprintf(stderr, "Error: '%s' is out of range.\n", str);
        return false;
    }
	if (val < 0) { // Use (val <= 0) if zero length is also invalid
        fprintf(stderr, "Error: Length cannot be negative (%ld).\n", val);
        return false;
    }

	options->len = (int)val;
	return true;
}