#include <stdio.h>
#include <stdlib.h>
#include <errno.h>


long parse_long(const char *n) {
    char *end;
    long value = strtol(n, &end, 10);
    if (errno || end == n) {
        perror("parse");
        return -1;
    }
    return value;
}