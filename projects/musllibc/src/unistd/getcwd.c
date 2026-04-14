#include <unistd.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include "syscall.h"

char *getcwd(char *buf, size_t size)
{
	if (!buf) {
		char tmp[PATH_MAX];
		if (syscall(SYS_getcwd, tmp, PATH_MAX) < 0) return 0;
		return strdup(tmp);
	}
	if (!size) {
		errno = EINVAL;
		return 0;
	}
	if (syscall(SYS_getcwd, buf, size) < 0) return 0;
	return buf;
}
