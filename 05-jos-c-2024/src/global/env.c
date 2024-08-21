#include <stdlib.h>
#include "global.h"

static bool debug = false;

void setup_global(void)
{
    char *env = getenv("DEBUG");

    if (!env) {
        debug = false;
        return;
    }
    debug = atoi(env);
}

void set_debug(bool is_debug)
{
    debug = is_debug;
}

bool is_debug(void)
{
    return debug;
}
