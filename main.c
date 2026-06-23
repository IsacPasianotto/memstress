#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "cli_interface.h"

int main(int argc, char *argv[])
{
    options_t opts;
    parse_arguments(argc, argv, &opts);

    printf("For now nothing is implemented yet!");

    return EXIT_SUCCESS;
}
