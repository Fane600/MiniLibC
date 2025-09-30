#ifndef __TIME_H__
#define __TIME_H__ 1
#define time_t long

#ifdef __cplusplus
extern "C" {
#endif

#include <internal/io.h>
#include <internal/types.h>

struct timespec {
    time_t  tv_sec;        // secunde
    long  tv_nsec;       // nanosecunde
};

void nanosleep(const struct timespec *req, struct timespec *rem);


#ifdef __cplusplus
}
#endif

#endif
