#include "ls.h"
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>

int show_all = 0;
int long_format = 0;

int main(const int argc, char* argv[])
{
    int opt;

    while ((opt = getopt(argc, argv, "al")) != -1)
    {
        switch (opt)
        {
            case 'a':
                show_all = 1;
                break;
            case 'l':
                long_format = 1;
                break;
            default:
                fprintf(stderr, "usage: %s [-a] [path]\n", argv[0]);
                return 1;
        }
    }

    const char* path = optind < argc ? argv[optind] : ".";

    DIR* dir = opendir(path);

    if (!dir)
    {
        perror("opendir");
        return 1;
    }

    int cap = 10;
    FileEntry* entries = malloc(cap * sizeof(FileEntry));
    if (!entries)
    {
        perror("malloc");
        closedir(dir);
        return 1;
    }

    int count = 0;

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL)
    {
        if (!show_all && entry->d_name[0] == '.') continue;

        struct stat st;
        int has_st = 0;

        if (long_format)
        {
            char fullPath[4096];
            snprintf(fullPath, sizeof(fullPath), "%s/%s", path, entry->d_name);
            if (lstat(fullPath, &st) == 0)
            {
                has_st = 1;
            }
            else
            {
                perror(entry->d_name);
            }
        }

        if (add_entry(&entries, &count, &cap, entry->d_name, long_format ? &st : NULL, has_st) != 0)
        {
            perror("realloc");
            free_entries(&entries);
            closedir(dir);
            return 1;
        }
    }

    closedir(dir);

    sort_entries(entries, count);

    int max_user = 0, max_group = 0, max_size = 0, max_filename = 0;
    compute_width(entries, count, &max_user, &max_group, &max_size, &max_filename);

    if (long_format)
    {
        for (int i = 0; i < count; i++)
        {
            if (entries[i].has_st)
                print_long_entry(&entries[i], max_user, max_group, max_size);
            else
                printf("? %s\n", entries[i].name);
        }
    }
    else
    {
        if (!isatty(STDOUT_FILENO))
        {
            for (int i = 0; i < count; i++)
            {
                printf("%s\n", entries[i].name);
            }
        }
        else
        {
            const int term_width = get_terminal_width();
            const int col_width = max_filename + 2;
            int cols = term_width / col_width;
            if (cols < 1) cols = 1;
            const int rows = (count + cols - 1) / cols;
            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    const int idx = r + c * rows;
                    if (idx >= 0 && idx < count)
                    {
                        printf("%-*s", col_width, entries[idx].name);
                    }
                }
            }
            putchar('\n');
        }
    }

    free_entries(&entries);

    return 0;
}
