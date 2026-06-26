#include "../include/ls.h"
#include <stdlib.h>
#include <string.h>


FileEntry* create_entries(const int initial_cap)
{
    return malloc(initial_cap * sizeof(FileEntry));
}

void free_entries(FileEntry** entries)
{
    if (entries && *entries)
    {
        free(*entries);
        *entries = NULL;
    }
}

int add_entry(FileEntry** entries, int* count, int* cap, const char* name, const struct stat* st, const int has_st)
{
    if (*count >= *cap)
    {
        *cap *= 2;
        FileEntry* new_entries = realloc(*entries, *cap);
        if (!new_entries)
            return -1;

        *entries = new_entries;
    }

    strcpy((*entries)[*count].name, name);

    if (has_st && st)
    {
        (*entries)[*count].st = *st;
        (*entries)[*count].has_st = has_st;
    }
    else
    {
        (*entries)[*count].has_st = 0;
    }

    (*count)++;

    return 0;
}

void sort_entries(FileEntry* entries, const int count)
{
    qsort(entries, count, sizeof(FileEntry), compare_entries);
}

int compare_entries(const void* a, const void* b)
{
    const FileEntry* ea = a;
    const FileEntry* eb = b;
    return strcmp(ea->name, eb->name);
}
