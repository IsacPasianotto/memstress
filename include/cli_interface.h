#ifndef MEMSTRESS_CLI_INTERFACE_H
#define MEMSTRESS_CLI_INTERFACE_H

#ifndef CLI_OPTS
#define CLI_OPTS
    typedef struct
    {
        char *size_to_alloc;
        double percentage_to_fill;
        char percentage;
        char make_bw_estimate;
        unsigned int time_to_run;
        unsigned int number_of_runs;
        unsigned int seconds_across_runs;
    } options_t;
#endif

void parse_arguments(int argc, char *argv[], options_t *opts);

#endif