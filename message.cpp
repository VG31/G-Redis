#include <stdio.h>
#include <stdlib.h>

#include "message.h"

void message(const char *text) {
    fprintf(stderr, "%s\n", text);
}