//
// Created by edi on 10/24/25.
//

// SPDX-License-Identifier: BSD-3-Clause
#include <unistd.h>
#include <string.h>
#include <errno.h>

int puts(const char *s)
{
    if (s == NULL) {
        errno = EINVAL;
        return -1;
    }

    size_t len = 0;

    while (s[len] != '\0')
        len++;

    if (write(1, s, len) < 0) {
        return -1;
    }

    if (write(1, "\n", 1) < 0) {
        return -1;
    }

    return (int)(len + 1);
}
