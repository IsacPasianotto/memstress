#ifndef MEMSTRESS_LOG_TO_FILE_H
#define MEMSTRESS_LOG_TO_FILE_H

#ifndef EVENT_FILENAME
#define EVENT_FILENAME "memstress_events.log"
#endif

#ifndef CSV_FILENAME
#define CSV_FILENAME "memstress.csv"
#endif

void write_event_to_file(const char* msg, const char* file_name);

void write_csv_header(const char* filename);
void write_bw_record(const char* filename, const char* sim_type, double value);

#endif