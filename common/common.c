#include "common.h"
#include <fcntl.h>
#include <io.h>
#include <stdlib.h>
#include <string.h>

void winux_set_binary_mode(void) {
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);
}

void winux_error(const char *program, const char *message) {
    fprintf(stderr, "%s: %s\n", program, message);
}

void winux_error_file(const char *program, const char *filename) {
    DWORD err = GetLastError();
    char *msg = NULL;
    FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&msg, 0, NULL);
    
    if (msg) {
        size_t len = strlen(msg);
        while (len > 0 && (msg[len - 1] == '\n' || msg[len - 1] == '\r')) {
            msg[--len] = '\0';
        }
        fprintf(stderr, "%s: cannot access '%s': %s\n", program, filename, msg);
        LocalFree(msg);
    } else {
        fprintf(stderr, "%s: cannot access '%s': Unknown error\n", program, filename);
    }
}

int winux_is_directory(const char *path) {
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return 0;
    }
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

int winux_file_exists(const char *path) {
    DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES;
}

char *winux_normalize_path(const char *path) {
    size_t len = strlen(path);
    char *result = malloc(len + 1);
    if (!result) return NULL;
    
    for (size_t i = 0; i <= len; i++) {
        if (path[i] == '\\') {
            result[i] = '/';
        } else {
            result[i] = path[i];
        }
    }
    return result;
}
