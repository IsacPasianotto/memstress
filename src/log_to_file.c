#include <stdio.h>
#include <time.h>

#include "log_to_file.h"

void write_event_to_file(const char* msg, const char* file_name)
{
    FILE* file = fopen(file_name, "a");
    if(file == NULL)
        return;
    time_t now = time(NULL);
    char* timestamp = ctime(&now);
    fprintf(file, "%s -- %s\n", timestamp, msg);
    fclose(file);
}

void write_csv_header(const char* filename)
{
    // override any existing file
    FILE* file = fopen(filename, "w");
    if (file == NULL)
        return;
    fprintf(file, "simulation,bw\n");
    fclose(file);
}

void write_bw_record(const char* filename, const char* sim_type, double value)
{
    FILE* file = fopen(filename, "a"); // "a" appends a row each call
    if (file == NULL)
        return;
    fprintf(file, "%s,%f\n", sim_type, value);
    fclose(file);
}