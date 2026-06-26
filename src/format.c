#include "../include/ls.h"
#include <pwd.h>
#include <grp.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

void mode_string(const mode_t mode, char* str)
{
    if (S_ISDIR(mode)) str[0] = 'd';
    else if (S_ISLNK(mode)) str[0] = 'l';
    else if (S_ISCHR(mode)) str[0] = 'c';
    else if (S_ISBLK(mode)) str[0] = 'b';
    else if (S_ISFIFO(mode)) str[0] = 'p';
    else if (S_ISSOCK(mode)) str[0] = 's';
    else str[0] = '-';

    str[1] = mode & S_IRUSR ? 'r' : '-';
    str[2] = mode & S_IWUSR ? 'w' : '-';
    str[3] = mode & S_IXUSR ? 'x' : '-';
    str[4] = mode & S_IRGRP ? 'r' : '-';
    str[5] = mode & S_IWGRP ? 'w' : '-';
    str[6] = mode & S_IXGRP ? 'x' : '-';
    str[7] = mode & S_IROTH ? 'r' : '-';
    str[8] = mode & S_IWOTH ? 'w' : '-';
    str[9] = mode & S_IXOTH ? 'x' : '-';

    str[10] = '\0';
}

void print_long_entry(const FileEntry* entry, const int max_user, const int max_group, const int max_size)
{
    char modes[11];
    mode_string(entry->st.st_mode, modes);

    const struct passwd* pw = getpwuid(entry->st.st_uid);
    const struct group* gr = getgrgid(entry->st.st_gid);

    const char* user = pw ? pw->pw_name : "?";
    const char* group = gr ? gr->gr_name : "?";

    char timebuf[64];
    const struct tm* tm = localtime(&entry->st.st_mtim.tv_sec);
    strftime(timebuf, sizeof(timebuf), "%b %e %H:%M", tm);

    printf(
        "%s %*lu %-*s %-*s %*ld %s %s\n",
        modes,
        4, (unsigned long)entry->st.st_nlink,
        max_user, user,
        max_group, group,
        max_size, (long)entry->st.st_size,
        timebuf,
        entry->name
    );
}

void compute_width(const FileEntry* entries, const int count, int* max_user, int* max_group, int* max_size, int* max_filename)
{
    *max_user = *max_group = *max_size = *max_filename = 0;

    for (int i = 0; i < count; i++)
    {
        const int len_name = (int)strlen(entries[i].name);
        if (len_name > *max_filename) *max_filename = len_name;

        if (!entries[i].has_st) continue;

        const struct passwd* pw = getpwuid(entries[i].st.st_uid);
        const struct group* gr = getgrgid(entries[i].st.st_gid);

        const int u_len = pw ? (int)strlen(pw->pw_name) : 1;
        const int g_len = gr ? (int)strlen(gr->gr_name) : 1;
        const int s_len = snprintf(NULL, 0, "%ld", (long)entries[i].st.st_size);

        if (u_len > *max_user) *max_user = u_len;
        if (g_len > *max_group) *max_group = g_len;
        if (s_len > *max_size) *max_size = s_len;
    }
}
