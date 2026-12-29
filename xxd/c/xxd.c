#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct Options Options;
struct Options {
	int cols;
	int len;
	char *input_file;
};

int parse_string_to_int(const char *str);
bool parse_args(int argc, char *argv[], Options *options);
int try_parse_int_option(int argc, char *argv[], int *i, const char *short_flag, const char *long_flag, int *out_val);

int main(int argc, char *argv[])
{
	Options options = {0};
    if(!parse_args(argc, argv, &options)) 
	{
        return EXIT_FAILURE;
    }

	printf("Flag: -c     | -cols - Value: %d\n", options.cols);
	printf("Flag: -l     | -len  - Value: %d\n", options.len);
	printf("Flag: infile         - Value: %s\n", options.input_file);

	return EXIT_SUCCESS;
}
	
bool parse_args(int argc, char *argv[], Options *options)
{
	for(int i = 1; i < argc; i++)
	{
		int res;

        res = try_parse_int_option(argc, argv, &i, "-c", "-cols", &options->cols);
        if(res == -1) { return false; }
        if(res == 1)  { continue; }

        res = try_parse_int_option(argc, argv, &i, "-l", "-len", &options->len);
        if(res == -1) { return false; }
        if(res == 1)  { continue; }

        if(argv[i][0] == '-') 
		{
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            return false;
        }
        if(options->input_file != NULL) 
		{
            fprintf(stderr, "Error: Unexpected extra argument '%s'\n", argv[i]);
            return false;
        }
        options->input_file = argv[i];
	}

	return true;
}

int parse_string_to_int(const char *str) {
    if(str == NULL || *str == '\0') 
	{
        fprintf(stderr, "Error: Missing integer value.\n");
        return -1;
    }

    char *end = NULL;
    errno = 0;
    long val = strtol(str, &end, 10);

    if(end == str || *end != '\0') 
	{
        fprintf(stderr, "Error: '%s' is not a valid integer.\n", str);
        return -1;
    }
    if((errno == ERANGE && (val == LONG_MAX || val == LONG_MIN)) || val > INT_MAX || val < INT_MIN) 
	{
        fprintf(stderr, "Error: '%s' is out of range.\n", str);
        return -1;
    }
    if(val < 0) 
	{
        fprintf(stderr, "Error: Value cannot be negative (%ld).\n", val);
        return -1;
    }

    return (int)val;
}

int try_parse_int_option(int argc, char *argv[], int *i, const char *short_flag, const char *long_flag, int *out_val) 
{
    const char *arg = argv[*i];

    if(strcmp(arg, short_flag) == 0 || strcmp(arg, long_flag) == 0) 
	{
        if(*i + 1 >= argc) 
		{
            fprintf(stderr, "Error: %s requires a value.\n", arg);
            return -1;
        }
        int parsed = parse_string_to_int(argv[++(*i)]);
        if(parsed == -1) { return -1; }
        *out_val = parsed;
        return 1;
    }

    size_t long_len = strlen(long_flag);
    if(strncmp(arg, long_flag, long_len) == 0 && arg[long_len] != '\0') 
	{
        int parsed = parse_string_to_int(arg + long_len);
        if(parsed == -1) { return -1; }
        *out_val = parsed;
        return 1;
    }

    size_t short_len = strlen(short_flag);
    if(strncmp(arg, short_flag, short_len) == 0 && arg[short_len] != '\0') 
	{
        int parsed = parse_string_to_int(arg + short_len);
        if (parsed == -1) { return -1; }
        *out_val = parsed;
        return 1;
    }

    return 0;
}