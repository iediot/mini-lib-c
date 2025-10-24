// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */
	long ret = syscall(__NR_openat, AT_FDCWD, filename, flags, 0);

	if (ret < 0) {
		errno = (int)-ret;
		return -1;
	}

	return (int)ret;
}
