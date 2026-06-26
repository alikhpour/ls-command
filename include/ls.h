#ifndef LS_H
#define LS_H

#include <sys/stat.h>

extern int show_all;
extern int long_format;

typedef struct
{
    char name[256];
    struct stat st;
    int has_st;
} FileEntry;

void mode_string(mode_t mode, char* str);
void print_long_entry(const FileEntry* entry, int max_user, int max_group, int max_size);
void compute_width(const FileEntry* entries, int count, int* max_user, int* max_group, int* max_size, int* max_filename);

int get_terminal_width(void);

FileEntry* create_entries(int initial_cap);
void free_entries(FileEntry** entries);
int add_entry(FileEntry** entries, int* count, int* cap, const char* name, const struct stat* st, int has_st);
void sort_entries(FileEntry* entries, int count);

int compare_entries(const void* a, const void* b);

#endif //LS_H
