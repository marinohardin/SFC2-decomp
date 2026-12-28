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

#include <windows.h>
#include <errno.h>
#include <time.h>

long fn_00746c80(int fd);

// HYPOTHESIS: 0x0075a656 passes access time followed by modification time.
// A null argument selects the current time for both fields.
// FUNCTION: STARFLEETOP 0x0075a68d
int fn_0075a68d(int fd, struct _utimbuf* times)
{
	struct _utimbuf now;
	if (!times)
	{
		time(&now.modtime);
		now.actime = now.modtime;
		times = &now;
	}
	SYSTEMTIME local;
	FILETIME temp, modified, accessed;
	struct tm* parts = localtime(&times->modtime);
	if (!parts)
		goto error;
	local.wYear = (WORD)(parts->tm_year + 1900);
	local.wMonth = (WORD)(parts->tm_mon + 1);
	local.wDay = (WORD)parts->tm_mday;
	local.wHour = (WORD)parts->tm_hour;
	local.wMinute = (WORD)parts->tm_min;
	local.wSecond = (WORD)parts->tm_sec;
	local.wMilliseconds = 0;
	if (!SystemTimeToFileTime(&local, &temp) || !LocalFileTimeToFileTime(&temp, &modified))
		goto error;
	parts = localtime(&times->actime);
	if (!parts)
		goto error;
	local.wYear = (WORD)(parts->tm_year + 1900);
	local.wMonth = (WORD)(parts->tm_mon + 1);
	local.wDay = (WORD)parts->tm_mday;
	local.wHour = (WORD)parts->tm_hour;
	local.wMinute = (WORD)parts->tm_min;
	local.wSecond = (WORD)parts->tm_sec;
	local.wMilliseconds = 0;
	if (!SystemTimeToFileTime(&local, &temp) || !LocalFileTimeToFileTime(&temp, &accessed))
		goto error;
	if (SetFileTime((HANDLE)fn_00746c80(fd), 0, &accessed, &modified))
		return 0;
error:
	errno = EINVAL;
	return -1;
}
