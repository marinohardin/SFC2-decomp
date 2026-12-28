// Unit:      unsorted/fn_0075A000.cpp
// Functions: 0x0075a650 to 0x0075affc, 48 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <sys/utime.h>

int fn_007475e2(const char* path, int flags, ...);
int fn_0075a68d(int fd, struct _utimbuf* times);
int fn_0073ca17(int fd);

// The caller at 0x006d0b70 passes a _utimbuf filled from the received file stamp.
// FUNCTION: STARFLEETOP 0x0075a656
int fn_0075a656(const char* path, struct _utimbuf* times)
{
	int fd = fn_007475e2(path, 0x8002);
	if (fd < 0)
		return -1;
	int result = fn_0075a68d(fd, times);
	fn_0073ca17(fd);
	return result;
}
