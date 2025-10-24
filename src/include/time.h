//
// Created by edi on 10/24/25.
//

// SPDX-License-Identifier: BSD-3-Clause
#ifndef _TIME_H
#define _TIME_H

#ifndef __time_t_defined
typedef long time_t;
#define __time_t_defined 1
#endif

struct timespec {
    time_t tv_sec;
    long   tv_nsec;
};

int nanosleep(const struct timespec *req, struct timespec *rem);
unsigned int sleep(unsigned int seconds);

#endif /* _TIME_H */
