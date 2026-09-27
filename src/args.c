#include "args.h"

#include <errno.h>
#include <stdlib.h>

#include "example_graph.h"

bool args_parse_grid_side(const char *text, int *side) {
    /* strtol (em vez de atoi) permite detectar texto que não é número. */
    char *end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return false;
    }
    if (value < 1 || value > EXAMPLE_GRID_MAX_SIDE) {
        return false;
    }
    *side = (int)value;
    return true;
}
