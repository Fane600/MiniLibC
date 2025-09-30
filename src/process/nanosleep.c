#include <time.h>
#include <internal/io.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>

void nanosleep(const struct timespec *req, struct timespec *rem) {
	syscall(__NR_nanosleep, req, rem);
}
