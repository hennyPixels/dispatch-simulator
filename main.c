#include "console.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    DispatcherConsole* console = console_create();
    if(!console) {
        fprintf(stderr, "Failed to initialize dispatcher console.\n");
        return EXIT_FAILURE;
    }

    console_run(console);

    console_destroy(console);

    return EXIT_SUCCESS;
}
