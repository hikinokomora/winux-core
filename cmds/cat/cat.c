#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <io.h>
#include "../../common/argparse.h"
#include "../../common/common.h"

#define BUFFER_SIZE 4096

// Option flags
static int opt_show_all = 0;       // -A
static int opt_number_nonblank = 0; // -b
static int opt_e = 0;              // -e
static int opt_show_ends = 0;      // -E
static int opt_number = 0;         // -n
static int opt_squeeze_blank = 0;  // -s
static int opt_t = 0;              // -t
static int opt_show_tabs = 0;      // -T
static int opt_show_nonprinting = 0; // -v
static int opt_help = 0;

static argparse_option options[] = {
    {'A', "show-all", ARGPARSE_OPT_BOOL, &opt_show_all, "equivalent to -vET"},
    {'b', "number-nonblank", ARGPARSE_OPT_BOOL, &opt_number_nonblank, "number nonempty output lines, overrides -n"},
    {'e', NULL, ARGPARSE_OPT_BOOL, &opt_e, "equivalent to -vE"},
    {'E', "show-ends", ARGPARSE_OPT_BOOL, &opt_show_ends, "display $ at end of each line"},
    {'n', "number", ARGPARSE_OPT_BOOL, &opt_number, "number all output lines"},
    {'s', "squeeze-blank", ARGPARSE_OPT_BOOL, &opt_squeeze_blank, "suppress repeated empty output lines"},
    {'t', NULL, ARGPARSE_OPT_BOOL, &opt_t, "equivalent to -vT"},
    {'T', "show-tabs", ARGPARSE_OPT_BOOL, &opt_show_tabs, "display TAB characters as ^I"},
    {'v', "show-nonprinting", ARGPARSE_OPT_BOOL, &opt_show_nonprinting, "use ^ and M- notation, except for LFD and TAB"},
    {0, "help", ARGPARSE_OPT_BOOL, &opt_help, "display this help and exit"},
};

static int line_number = 1;

static void cat_stream_raw(FILE *fp) {
    char buffer[BUFFER_SIZE];
    size_t n;
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        fwrite(buffer, 1, n, stdout);
    }
}

static void cat_stream_cooked(FILE *fp) {
    int ch;
    int last_ch = '\n'; // Pretend we started with a newline for line numbering
    int squeezed = 0;

    while ((ch = getc(fp)) != EOF) {
        // Squeeze blank logic
        if (opt_squeeze_blank) {
            if (last_ch == '\n' && ch == '\n') {
                if (squeezed) continue;
                squeezed = 1;
            } else {
                squeezed = 0;
            }
        }

        // Line numbering logic
        if (last_ch == '\n') {
            if (opt_number_nonblank) {
                if (ch != '\n') {
                    // Start of line, print number
                    printf("%6d\t", line_number++);
                }
            } else if (opt_number) {
                 printf("%6d\t", line_number++);
            }
        }

        // Process character
        if (ch == '\n') {
            if (opt_show_ends) {
                putchar('$');
            }
            putchar(ch);
        } else if (ch == '\t') {
            if (opt_show_tabs) {
                printf("^I");
            } else {
                putchar(ch);
            }
        } else if (opt_show_nonprinting && ch != '\n' && ch != '\t') {
            unsigned char muc = (unsigned char)ch;
            if (muc >= 128) {
                printf("M-");
                muc -= 128;
            }
            if (muc < 32) {
                printf("^%c", muc + 64);
            } else if (muc == 127) {
                printf("^?");
            } else {
                putchar(muc);
            }
        } else {
            putchar(ch);
        }

        last_ch = ch;
    }
}

static int cat_file(const char *path) {
    FILE *fp;
    int is_stdin = 0;

    if (strcmp(path, "-") == 0) {
        fp = stdin;
        is_stdin = 1;
    } else {
        fp = fopen(path, "rb");
        if (!fp) {
            winux_error_file("cat", path);
            return WINUX_EXIT_FAILURE;
        }
    }

    // Check if any cooking flag is set
    if (opt_show_all || opt_number || opt_number_nonblank || 
        opt_show_ends || opt_show_tabs || opt_squeeze_blank || opt_show_nonprinting || opt_e || opt_t) {
        cat_stream_cooked(fp);
    } else {
        cat_stream_raw(fp);
    }

    if (!is_stdin) {
        fclose(fp);
    }
    return WINUX_EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    winux_set_binary_mode();
    
    argparse_t parser;
    argparse_init(&parser, options, sizeof(options) / sizeof(options[0]));

    if (argparse_parse(&parser, argc, argv) != 0) {
        return WINUX_EXIT_ERROR;
    }

    if (opt_help) {
        argparse_usage(&parser);
        return WINUX_EXIT_SUCCESS;
    }

    // Handle implications
    if (opt_show_all) {
        opt_show_nonprinting = 1;
        opt_show_ends = 1;
        opt_show_tabs = 1;
    }
    if (opt_e) {
        opt_show_nonprinting = 1;
        opt_show_ends = 1;
    }
    if (opt_t) {
        opt_show_nonprinting = 1;
        opt_show_tabs = 1;
    }

    int exit_code = WINUX_EXIT_SUCCESS;

    if (parser.arg_count == 0) {
        if (cat_file("-") != WINUX_EXIT_SUCCESS) {
            exit_code = WINUX_EXIT_FAILURE;
        }
    } else {
        for (int i = 0; i < parser.arg_count; i++) {
            if (cat_file(parser.args[i]) != WINUX_EXIT_SUCCESS) {
                exit_code = WINUX_EXIT_FAILURE;
            }
        }
    }

    return exit_code;
}
