#ifndef MEMSTRESS_LOG_TO_FILE_H
#define MEMSTRESS_LOG_TO_FILE_H

#ifndef EVENT_FILENAME
#define EVENT_FILENAME "memstress_events.log"
#endif


void write_event_to_file(const char* msg, const char* file_name);

#endif