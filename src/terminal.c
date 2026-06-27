#include "../include/ls.h"
#include <sys/ioctl.h>
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

int get_terminal_width(void)
{
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0)
        return ws.ws_col;

    const char* col = getenv("COLUMNS");
    if (col && *col != '\0')
    {
        char* end;
        const long val = strtol(col, &end, 10);
        if (*end == '\0' && val > 0 && val < INT_MAX)
            return (int)val;
    }

    return 80;
}
