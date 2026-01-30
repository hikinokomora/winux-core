#include "argparse.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void argparse_init(argparse_t *parser, argparse_option *options, int option_count) {
    parser->options = options;
    parser->option_count = option_count;
    parser->args = NULL;
    parser->arg_count = 0;
    parser->program_name = NULL;
}

static argparse_option *find_short_option(argparse_t *parser, char c) {
    for (int i = 0; i < parser->option_count; i++) {
        if (parser->options[i].short_name == c) {
            return &parser->options[i];
        }
    }
    return NULL;
}

static argparse_option *find_long_option(argparse_t *parser, const char *name) {
    for (int i = 0; i < parser->option_count; i++) {
        if (parser->options[i].long_name && strcmp(parser->options[i].long_name, name) == 0) {
            return &parser->options[i];
        }
    }
    return NULL;
}

static int process_option(argparse_option *opt, const char *value) {
    switch (opt->type) {
        case ARGPARSE_OPT_BOOL:
            *(int *)opt->value = 1;
            break;
        case ARGPARSE_OPT_STRING:
            *(const char **)opt->value = value;
            break;
        case ARGPARSE_OPT_INT:
            if (value) {
                *(int *)opt->value = atoi(value);
            }
            break;
    }
    return 0;
}

int argparse_parse(argparse_t *parser, int argc, char **argv) {
    static const char *args_storage[ARGPARSE_MAX_ARGS];
    parser->args = args_storage;
    parser->arg_count = 0;
    parser->program_name = argv[0];

    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (arg[0] == '-' && arg[1] == '-') {
            if (arg[2] == '\0') {
                for (i++; i < argc; i++) {
                    args_storage[parser->arg_count++] = argv[i];
                }
                break;
            }

            char *eq = strchr(arg + 2, '=');
            char name_buf[128];
            const char *value = NULL;

            if (eq) {
                size_t len = eq - (arg + 2);
                if (len >= sizeof(name_buf)) len = sizeof(name_buf) - 1;
                memcpy(name_buf, arg + 2, len);
                name_buf[len] = '\0';
                value = eq + 1;
            } else {
                strncpy(name_buf, arg + 2, sizeof(name_buf) - 1);
                name_buf[sizeof(name_buf) - 1] = '\0';
            }

            argparse_option *opt = find_long_option(parser, name_buf);
            if (!opt) {
                fprintf(stderr, "%s: unrecognized option '--%s'\n", parser->program_name, name_buf);
                return -1;
            }

            if (opt->type != ARGPARSE_OPT_BOOL && !value && i + 1 < argc) {
                value = argv[++i];
            }
            process_option(opt, value);

        } else if (arg[0] == '-' && arg[1] != '\0') {
            for (int j = 1; arg[j] != '\0'; j++) {
                argparse_option *opt = find_short_option(parser, arg[j]);
                if (!opt) {
                    fprintf(stderr, "%s: invalid option -- '%c'\n", parser->program_name, arg[j]);
                    return -1;
                }

                if (opt->type != ARGPARSE_OPT_BOOL) {
                    const char *value = NULL;
                    if (arg[j + 1] != '\0') {
                        value = &arg[j + 1];
                    } else if (i + 1 < argc) {
                        value = argv[++i];
                    }
                    process_option(opt, value);
                    break;
                } else {
                    process_option(opt, NULL);
                }
            }
        } else {
            args_storage[parser->arg_count++] = arg;
        }
    }

    return 0;
}

void argparse_usage(argparse_t *parser) {
    fprintf(stderr, "Usage: %s [OPTIONS] [ARGS]\n", parser->program_name);
    fprintf(stderr, "Options:\n");
    for (int i = 0; i < parser->option_count; i++) {
        argparse_option *opt = &parser->options[i];
        if (opt->short_name && opt->long_name) {
            fprintf(stderr, "  -%c, --%-16s %s\n", opt->short_name, opt->long_name, opt->help ? opt->help : "");
        } else if (opt->short_name) {
            fprintf(stderr, "  -%c                     %s\n", opt->short_name, opt->help ? opt->help : "");
        } else if (opt->long_name) {
            fprintf(stderr, "      --%-16s %s\n", opt->long_name, opt->help ? opt->help : "");
        }
    }
}
