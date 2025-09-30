#include <stdio.h>
#include <string.h>
#include <internal/io.h>
#include <unistd.h>

int puts(const char *str) {
    int  len_str = strlen(str);
    if (len_str == 0) {
        return -1;
    }
    write(1, str, len_str);
    write(1, "\n", 1);
    return 0;
}
