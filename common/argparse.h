#ifndef ARGPARSE_H
#define ARGPARSE_H

#include <windows.h>

#define ARGPARSE_MAX_OPTIONS 32
#define ARGPARSE_MAX_ARGS 256

typedef enum {
    ARGPARSE_OPT_BOOL,
    ARGPARSE_OPT_STRING,
    ARGPARSE_OPT_INT
} argparse_opt_type;

typedef struct {
    char short_name;
    const char *long_name;
    argparse_opt_type type;
    void *value;
    const char *help;
} argparse_option;

typedef struct {
    argparse_option *options;
    int option_count;
    const char **args;
    int arg_count;
    const char *program_name;
} argparse_t;

void argparse_init(argparse_t *parser, argparse_option *options, int option_count);
int argparse_parse(argparse_t *parser, int argc, char **argv);
void argparse_usage(argparse_t *parser);

#endif
