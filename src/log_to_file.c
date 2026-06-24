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
