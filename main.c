#include <stdio.h>
#include <omp.h>


int main(void) {
    printf("Hello, World!\n");

#ifdef DEBUG
    printf("Debug Mode enabled\n");
#endif

#pragma omp parallel
    {
        printf("Hello, I am thread %d in a world of %d \n", omp_get_thread_num(), omp_get_num_threads());
    }

    return 0;
}
