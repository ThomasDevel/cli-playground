#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#ifdef _WIN32
    #include <io.h>
    #include <fcntl.h>
    #define isatty _isatty
    #define fileno _fileno
#else
    #include <unistd.h>
#endif

#define CHUNK_SIZE 8192

typedef struct Options Options;
struct Options {
    size_t cols;
    size_t len;
    bool has_len_limit;
    char *input_file;
};

bool parse_string_to_size_t(const char *str, size_t *out);
bool parse_args(int argc, char *argv[], Options *options);
int try_parse_size_option(int argc, char *argv[], int *i, const char *short_flag, const char *long_flag, size_t *out_val);

int main(int argc, char *argv[])
{
    Options options = {
        .cols = 16,
        .len = 0,
        .has_len_limit = false,
        .input_file = NULL
    };

    if (!parse_args(argc, argv, &options)) {
        return EXIT_FAILURE;
    }

    if (options.cols == 0 || options.cols > 256) {
        fprintf(stderr, "Error: columns must be between 1 and 256.\n");
        return EXIT_FAILURE;
    }

    // Open file in binary mode, or fall back to stdin
    FILE *input = stdin;
    if (options.input_file != NULL && strcmp(options.input_file, "-") != 0) {
        input = fopen(options.input_file, "rb");
        if (input == NULL) {
            fprintf(stderr, "Unable to open file: %s\n", options.input_file);
            return EXIT_FAILURE;
        }
    } else if (isatty(fileno(stdin)) && options.input_file == NULL) {
        fprintf(stderr, "Usage: %s [-c cols] [-l len] [file]\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned char buffer[CHUNK_SIZE];
    size_t total_read = 0;

    while (!options.has_len_limit || total_read < options.len) {
        size_t to_read = sizeof(buffer);
        if (options.has_len_limit && (options.len - total_read) < to_read) {
            to_read = options.len - total_read;
        }

        size_t bytes_read = fread(buffer, 1, to_read, input);
        if (bytes_read == 0) {
            break; // EOF or read error
        }

        for (size_t offset = 0; offset < bytes_read; offset += options.cols) {
            size_t row_len = bytes_read - offset;
            if (row_len > options.cols) {
                row_len = options.cols;
            }

            printf("%08zx: ", total_read + offset);

            // Hex column
            for (size_t i = 0; i < row_len; i++) {
                printf("\033[1;32m%02x\033[0m", buffer[offset + i]);
                if (i % 2 == 1) {
                    putchar(' ');
                }
            }

            // Pad short final row
            for (size_t i = row_len; i < options.cols; i++) {
                printf("  ");
                if (i % 2 == 1) {
                    putchar(' ');
                }
            }

            putchar(' ');

            // ASCII column
            printf("\033[1;32m");
            for (size_t i = 0; i < row_len; i++) {
                unsigned char c = buffer[offset + i];
                putchar(isprint(c) ? c : '.');
            }
            printf("\033[0m\n");
        }

        total_read += bytes_read;
    }

    if (input != stdin) {
        fclose(input);
    }

    return EXIT_SUCCESS;
}

bool parse_args(int argc, char *argv[], Options *options)
{
    for (int i = 1; i < argc; i++) {
        int res;

        res = try_parse_size_option(argc, argv, &i, "-c", "-cols", &options->cols);
        if (res == -1) { return false; }
        if (res == 1)  { continue; }

        res = try_parse_size_option(argc, argv, &i, "-l", "-len", &options->len);
        if (res == -1) { return false; }
        if (res == 1)  {
            options->has_len_limit = true;
            continue;
        }

        // Allow "-" as a valid filename argument for stdin
        if (argv[i][0] == '-' && argv[i][1] != '\0') {
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            return false;
        }
        if (options->input_file != NULL) {
            fprintf(stderr, "Error: Unexpected extra argument '%s'\n", argv[i]);
            return false;
        }
        options->input_file = argv[i];
    }

    return true;
}

bool parse_string_to_size_t(const char *str, size_t *out)
{
    if (str == NULL || *str == '\0') {
        fprintf(stderr, "Error: Missing integer value.\n");
        return false;
    }

    while (isspace((unsigned char)*str)) {
        str++;
    }
    if (*str == '-' || *str == '\0') {
        fprintf(stderr, "Error: '%s' is not a valid positive integer.\n", str);
        return false;
    }

    char *end = NULL;
    errno = 0;
    unsigned long long val = strtoull(str, &end, 0);

    if (end == str || *end != '\0') {
        fprintf(stderr, "Error: '%s' is not a valid integer.\n", str);
        return false;
    }
    if (errno == ERANGE || val > SIZE_MAX) {
        fprintf(stderr, "Error: '%s' is out of range.\n", str);
        return false;
    }

    *out = (size_t)val;
    return true;
}

int try_parse_size_option(int argc, char *argv[], int *i, const char *short_flag, const char *long_flag, size_t *out_val)
{
    const char *arg = argv[*i];

    if (strcmp(arg, short_flag) == 0 || strcmp(arg, long_flag) == 0) {
        if (*i + 1 >= argc) {
            fprintf(stderr, "Error: %s requires a value.\n", arg);
            return -1;
        }
        if (!parse_string_to_size_t(argv[++(*i)], out_val)) {
            return -1;
        }
        return 1;
    }

    size_t long_len = strlen(long_flag);
    if (strncmp(arg, long_flag, long_len) == 0 && arg[long_len] != '\0') {
        if (!parse_string_to_size_t(arg + long_len, out_val)) {
            return -1;
        }
        return 1;
    }

    size_t short_len = strlen(short_flag);
    if (strncmp(arg, short_flag, short_len) == 0 && arg[short_len] != '\0') {
        if (!parse_string_to_size_t(arg + short_len, out_val)) {
            return -1;
        }
        return 1;
    }

    return 0;
}
