#include <ctype.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

#include "cli_interface.h"
#include "utils.h"

static void usage(const char *progname)
{
    fprintf(stderr,
            "Usage:\n"
            "  %s (-s SIZE | -p PERCENTAGE) "
            // "-x XOR_BITMASK_PERCENTAGE -t SECONDS\n\n"

            "Options:\n"
            "  -s, --size SIZE\n"
            "        Amount to allocate (e.g. 1024M, 8G, 1T)\n\n"

            "  -p, --percentage PERCENTAGE\n"
            "        Percentage to fill [0-100]\n\n"

            "  -e  --estimate\n"
            "        Estimate the RAM bandwidth and exit\n\n"

            "  -t, --time-to-run SECONDS\n"
            "        Runtime duration (>0)\n\n"

            "  -r --runs INTEGER\n"
            "        Number of runs to perform (>0)\n\n"

            "  -w --wait-time SECONDS\n"
            "        Wait time between runs (>0)\n\n",
            progname);
}


static double parse_percentage(const char *str)
{
    char *end;

    double value = strtod(str, &end);

    if (end == str || *end != '\0' || value < 0.0 || value > 100.0)
    {
        fprintf(stderr, "Invalid percentage: '%s'\n", str);
        exit(ERR_INVALID_ARGUMENTS);
    }

    return value;
}

static unsigned int parse_integers(const char *str)
{
    char *end;

    long value = strtol(str, &end, 10);

    if (*end != '\0' || value <= 0)
    {
        fprintf(stderr, "Invalid seconds value: '%s'\n", str);
        exit(ERR_INVALID_ARGUMENTS);
    }

    return (unsigned int)value;
}

static void validate_size(const char *str)
{
    char *end;

    long value = strtol(str, &end, 10);

    if (value <= 0)
    {
        fprintf(stderr, "Invalid size: '%s'  --- Examples: 2048K,  8M, 2G, 1T\n", str);
        exit(ERR_INVALID_ARGUMENTS);
    }

    if (*end == '\0')
    {
        fprintf(stderr, "Invalid size: '%s'  --- Examples: 2048K,  8M, 2G, 1T\n", str);
        exit(ERR_INVALID_ARGUMENTS);
    }

    if (end[1] != '\0')
    {
        fprintf(stderr, "Invalid size: '%s'  --- Examples: 2048K,  8M, 2G, 1T\n", str);
        exit(ERR_INVALID_ARGUMENTS);
    }

    switch (tolower(*end)) {
        case 'k':
        case 'K':
        case 'm':
        case 'M':
        case 'g':
        case 'G':
        case 't':
        case 'T':
            return;

        default:
            fprintf(stderr, "Invalid size: '%s'\n", str);
            exit(ERR_INVALID_ARGUMENTS);
    }
}


void parse_arguments(int argc, char *argv[], options_t *opts)
{
    int have_size = 0;
    int have_percentage = 0;
    int have_seconds = 0;
    // default
    opts->size_to_alloc = NULL;
    opts->percentage_to_fill = 0.0;
    opts->make_bw_estimate = 0;
    opts->time_to_run = 0;
    opts->number_of_runs = 15;
    opts->seconds_across_runs = 30;

    static struct option long_options[] =
    {
        {"size", required_argument, NULL, 's'},
        {"percentage", required_argument, NULL, 'p'},
        {"estimate", no_argument, NULL, 'e'},
        {"time-to-run", required_argument, NULL, 't'},
        {"runs", required_argument, NULL, 'r'},
        {"wait-time", required_argument, NULL, 'w'},
    };

    int c;

    while ((c = getopt_long(argc, argv, "s:p:et:r:w:", long_options, NULL)) != -1)
    {
        switch (c)
        {
            case 's':
                validate_size(optarg);
                opts->size_to_alloc = optarg;
                have_size = 1;
                break;

            case 'p':
                opts->percentage_to_fill = parse_percentage(optarg);
                have_percentage = 1;
                break;

            case 't':
                opts->time_to_run = parse_integers(optarg);
                have_seconds = 1;
                break;
            case 'e':
                opts->make_bw_estimate = 1;
                break;

            case 'r':
                opts->number_of_runs = parse_integers(optarg);
                break;

            case 'w':
                opts->seconds_across_runs = parse_integers(optarg);
                break;

            default:
                usage(argv[0]);
                exit(ERR_INVALID_ARGUMENTS);
        }
    }

    if (have_size == have_percentage)
    {
        fprintf(stderr,
                "Error: exactly one of --size or --percentage must be specified.\n\n");

        usage(argv[0]);
        exit(ERR_INVALID_ARGUMENTS);
    }

    if (!have_seconds)
    {
        fprintf(stderr,
                "Error: -t / --time-to-run  is required.\n\n");

        usage(argv[0]);
        exit(ERR_INVALID_ARGUMENTS);
    }

#ifdef DEBUG
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " ------ parsed config ------\n");
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " size_to_alloc: \t %s\n", opts->size_to_alloc);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " percentage_to_fill:\t %.2f\n", opts->percentage_to_fill);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " make_bw_estimate: \t %d\n", opts->make_bw_estimate);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " seconds_to_run: \t %u\n", opts->time_to_run);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " number_of_runs: \t %u\n", opts->number_of_runs);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " seconds_across_runs: \t %u\n", opts->seconds_across_runs);
    printf(GREEN "[ debug - parse_arguments ]" RESET_COL " ---------------------------\n");
#endif
}