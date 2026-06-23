#ifndef MEMSTRESS_UTILS_H
#define MEMSTRESS_UTILS_H

#ifndef DEBUG_COLS
    #define DEBUG_COLS
    #define GREEN "\x1b[32m"
    #define RED "\x1b[31m"
    #define CYAN "\x1b[36m"
    #define RESET_COL "\x1b[0m"
#endif

#ifndef ERR_CODES
#define ERR_CODES
enum error_code
{
    ERR_INVALID_ARGUMENTS = 1,
    ERR_SYSCONF_FAILED = 2,
    ERR_MEMORY_ALLOCATION_FAILED = 3,
};
#endif


#endif
