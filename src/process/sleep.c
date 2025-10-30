//
// Created by edi on 10/24/25.
//

// SPDX-License-Identifier: BSD-3-Clause
#include <time.h>
#include <errno.h>
#include <internal/syscall.h>

int nanosleep(const struct timespec *req, struct timespec *rem)
{
    long ret = syscall(__NR_nanosleep, req, rem);

    if (ret < 0) {
        errno = (int)-ret;
        return -1;
    }

    return 0;
}

unsigned int sleep(unsigned int seconds)
{
    struct timespec req = { (time_t)seconds, 0 }, rem = { 0, 0 };

    while (nanosleep(&req, &rem) == -1 && errno == EINTR) {
        req = rem;
    }

    return (unsigned int)rem.tv_sec;
}
