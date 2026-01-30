#ifndef WINUX_COMMON_H
#define WINUX_COMMON_H

#include <windows.h>
#include <stdio.h>

#define WINUX_EXIT_SUCCESS 0
#define WINUX_EXIT_FAILURE 1
#define WINUX_EXIT_ERROR 2

void winux_set_binary_mode(void);
void winux_error(const char *program, const char *message);
void winux_error_file(const char *program, const char *filename);
int winux_is_directory(const char *path);
int winux_file_exists(const char *path);
char *winux_normalize_path(const char *path);

#endif
