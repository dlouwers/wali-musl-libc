#include <sys/stat.h>
#include <fcntl.h>
#include "syscall.h"

int mknod(const char *path, mode_t mode, dev_t dev)
{
	/* wali: the LinuxOnTab kernel has the asm-generic table (no SYS_mknod),
	 * and its bridge does not translate SYS_mknod; use mknodat. */
	return syscall(SYS_mknodat, AT_FDCWD, path, mode, dev);
}
