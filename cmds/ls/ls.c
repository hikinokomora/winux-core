#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../../common/argparse.h"
#include "../../common/common.h"

typedef struct {
    char name[MAX_PATH];
    WIN32_FIND_DATAA data;
} file_entry;

static int opt_all = 0;
static int opt_long = 0;
static int opt_human = 0;
static int opt_help = 0;

static argparse_option options[] = {
    {'a', "all", ARGPARSE_OPT_BOOL, &opt_all, "do not ignore entries starting with ."},
    {'l', NULL, ARGPARSE_OPT_BOOL, &opt_long, "use a long listing format"},
    {'h', "human-readable", ARGPARSE_OPT_BOOL, &opt_human, "with -l, print human readable sizes"},
    {0, "help", ARGPARSE_OPT_BOOL, &opt_help, "display this help and exit"},
};

static int compare_entries(const void *a, const void *b) {
    const file_entry *ea = (const file_entry *)a;
    const file_entry *eb = (const file_entry *)b;
    return _stricmp(ea->name, eb->name);
}

static void format_size(ULONGLONG size, char *buf, size_t bufsize) {
    if (!opt_human) {
        snprintf(buf, bufsize, "%10llu", size);
        return;
    }
    
    const char *units[] = {"", "K", "M", "G", "T", "P"};
    int unit = 0;
    double dsize = (double)size;
    
    while (dsize >= 1024.0 && unit < 5) {
        dsize /= 1024.0;
        unit++;
    }
    
    if (unit == 0) {
        snprintf(buf, bufsize, "%10llu", size);
    } else {
        snprintf(buf, bufsize, "%9.1f%s", dsize, units[unit]);
    }
}

static void format_time(FILETIME *ft, char *buf, size_t bufsize) {
    SYSTEMTIME st, local;
    FileTimeToSystemTime(ft, &st);
    SystemTimeToTzSpecificLocalTime(NULL, &st, &local);
    
    time_t now;
    time(&now);
    struct tm *tm_now = localtime(&now);
    int current_year = tm_now->tm_year + 1900;
    
    static const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    
    if (local.wYear == current_year) {
        snprintf(buf, bufsize, "%s %2d %02d:%02d", 
                 months[local.wMonth - 1], local.wDay, local.wHour, local.wMinute);
    } else {
        snprintf(buf, bufsize, "%s %2d  %4d", 
                 months[local.wMonth - 1], local.wDay, local.wYear);
    }
}

static void format_mode(DWORD attrs, char *buf) {
    buf[0] = (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 'd' : '-';
    buf[1] = 'r';
    buf[2] = (attrs & FILE_ATTRIBUTE_READONLY) ? '-' : 'w';
    buf[3] = (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 'x' : '-';
    buf[4] = 'r';
    buf[5] = (attrs & FILE_ATTRIBUTE_READONLY) ? '-' : 'w';
    buf[6] = (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 'x' : '-';
    buf[7] = 'r';
    buf[8] = (attrs & FILE_ATTRIBUTE_READONLY) ? '-' : 'w';
    buf[9] = (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 'x' : '-';
    buf[10] = '\0';
}

static void print_entry_long(file_entry *entry) {
    char mode[12];
    char size_buf[16];
    char time_buf[16];
    
    format_mode(entry->data.dwFileAttributes, mode);
    
    ULONGLONG size = ((ULONGLONG)entry->data.nFileSizeHigh << 32) | entry->data.nFileSizeLow;
    format_size(size, size_buf, sizeof(size_buf));
    format_time(&entry->data.ftLastWriteTime, time_buf, sizeof(time_buf));
    
    printf("%s %3d %-8s %-8s %s %s %s\n",
           mode, 1, "user", "group", size_buf, time_buf, entry->name);
}

static void print_entry_short(file_entry *entry) {
    printf("%s\n", entry->name);
}

static int is_hidden(const char *name, DWORD attrs) {
    if (name[0] == '.') return 1;
    if (attrs & FILE_ATTRIBUTE_HIDDEN) return 1;
    return 0;
}

static int list_directory(const char *path) {
    char search_path[MAX_PATH];
    snprintf(search_path, sizeof(search_path), "%s\\*", path);
    
    WIN32_FIND_DATAA find_data;
    HANDLE find_handle = FindFirstFileA(search_path, &find_data);
    
    if (find_handle == INVALID_HANDLE_VALUE) {
        winux_error_file("ls", path);
        return WINUX_EXIT_FAILURE;
    }
    
    file_entry *entries = NULL;
    int count = 0;
    int capacity = 64;
    
    entries = malloc(capacity * sizeof(file_entry));
    if (!entries) {
        FindClose(find_handle);
        winux_error("ls", "memory allocation failed");
        return WINUX_EXIT_ERROR;
    }
    
    do {
        if (!opt_all && is_hidden(find_data.cFileName, find_data.dwFileAttributes)) {
            continue;
        }
        
        if (count >= capacity) {
            capacity *= 2;
            file_entry *new_entries = realloc(entries, capacity * sizeof(file_entry));
            if (!new_entries) {
                free(entries);
                FindClose(find_handle);
                winux_error("ls", "memory allocation failed");
                return WINUX_EXIT_ERROR;
            }
            entries = new_entries;
        }
        
        strncpy(entries[count].name, find_data.cFileName, MAX_PATH - 1);
        entries[count].name[MAX_PATH - 1] = '\0';
        entries[count].data = find_data;
        count++;
        
    } while (FindNextFileA(find_handle, &find_data));
    
    FindClose(find_handle);
    
    qsort(entries, count, sizeof(file_entry), compare_entries);
    
    for (int i = 0; i < count; i++) {
        if (opt_long) {
            print_entry_long(&entries[i]);
        } else {
            print_entry_short(&entries[i]);
        }
    }
    
    free(entries);
    return WINUX_EXIT_SUCCESS;
}

static int list_file(const char *path) {
    WIN32_FIND_DATAA find_data;
    HANDLE find_handle = FindFirstFileA(path, &find_data);
    
    if (find_handle == INVALID_HANDLE_VALUE) {
        winux_error_file("ls", path);
        return WINUX_EXIT_FAILURE;
    }
    
    FindClose(find_handle);
    
    file_entry entry;
    const char *name = strrchr(path, '\\');
    if (!name) name = strrchr(path, '/');
    if (name) name++; else name = path;
    
    strncpy(entry.name, name, MAX_PATH - 1);
    entry.name[MAX_PATH - 1] = '\0';
    entry.data = find_data;
    
    if (opt_long) {
        print_entry_long(&entry);
    } else {
        print_entry_short(&entry);
    }
    
    return WINUX_EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    argparse_t parser;
    argparse_init(&parser, options, sizeof(options) / sizeof(options[0]));
    
    if (argparse_parse(&parser, argc, argv) != 0) {
        return WINUX_EXIT_ERROR;
    }
    
    if (opt_help) {
        argparse_usage(&parser);
        return WINUX_EXIT_SUCCESS;
    }
    
    int exit_code = WINUX_EXIT_SUCCESS;
    
    if (parser.arg_count == 0) {
        exit_code = list_directory(".");
    } else if (parser.arg_count == 1) {
        const char *path = parser.args[0];
        if (winux_is_directory(path)) {
            exit_code = list_directory(path);
        } else if (winux_file_exists(path)) {
            exit_code = list_file(path);
        } else {
            winux_error_file("ls", path);
            exit_code = WINUX_EXIT_FAILURE;
        }
    } else {
        for (int i = 0; i < parser.arg_count; i++) {
            const char *path = parser.args[i];
            
            if (parser.arg_count > 1) {
                if (i > 0) printf("\n");
                printf("%s:\n", path);
            }
            
            int result;
            if (winux_is_directory(path)) {
                result = list_directory(path);
            } else if (winux_file_exists(path)) {
                result = list_file(path);
            } else {
                winux_error_file("ls", path);
                result = WINUX_EXIT_FAILURE;
            }
            
            if (result != WINUX_EXIT_SUCCESS) {
                exit_code = result;
            }
        }
    }
    
    return exit_code;
}
