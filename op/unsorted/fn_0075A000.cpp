// Unit:      unsorted/fn_0075A000.cpp
// Functions: 0x0075a650 to 0x0075affc, 48 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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

#include <math.h>
#include <string.h>

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);
struct fn_0073de16_result;
fn_0073de16_result* fn_0073de16(fn_0073de16_result* scratch, const char* text, unsigned int size, int scale, int radix);

// HYPOTHESIS: 0x0073de16 stores flags at +0, the input length at +4 and
// the converted double at +16 in its 24-byte result.
// FUNCTION: STARFLEETOP 0x0075a7c4
double fn_0075a7c4(const char* text, char** end)
{
	double scratch[3];
	double result;
	const char* start = text;
	while (g_0088eddc > 1 ? _isctype((unsigned char)*start, 8)
		: g_0088ebd0[(unsigned char)*start] & 8)
		++start;
	int* value = (int*)fn_0073de16((fn_0073de16_result*)scratch, start, strlen(start), 0, 0);
	if (end)
		*end = (char*)start + value[1];
	if (value[0] & 0x240)
	{
		result = 0.0;
		if (end)
			*end = (char*)text;
	}
	else if (value[0] & 0x81)
	{
		result = *start == '-' ? -HUGE_VAL : HUGE_VAL;
		errno = ERANGE;
	}
	else if (value[0] & 0x100)
	{
		result = 0.0;
		errno = ERANGE;
	}
	else
		result = *(double*)(value + 4);
	return result;
}

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
unsigned short fn_0075a898(unsigned short ch, FILE* stream);

// HYPOTHESIS: the wide file-buffer caller tests the low word for failure.
// FUNCTION: STARFLEETOP 0x0075a86e
unsigned short fn_0075a86e(unsigned short ch, FILE* stream)
{
	fn_0073a9ef(stream);
	unsigned short result = fn_0075a898(ch, stream);
	fn_0073aa41(stream);
	return result;
}

extern unsigned char* g_00c81a20[];
extern unsigned char g_0088f5c0[];
int fn_00746f7f(char* dest, unsigned short ch);
int fn_0073c1e1(int ch, FILE* stream);
int fn_0075abec(int ch, FILE* stream);

// HYPOTHESIS: output on a text descriptor can require a pair of bytes.
// The raw path writes one wide character at a time.
// FUNCTION: STARFLEETOP 0x0075a898
unsigned short fn_0075a898(unsigned short ch, FILE* stream)
{
	if (!(stream->_flag & 0x40) &&
		((stream->_file != -1 ? g_00c81a20[stream->_file >> 5] +
			(stream->_file & 31) * 36 : g_0088f5c0)[4] & 0x80))
	{
		char bytes[4];
		int n = fn_00746f7f(bytes, ch);
		if (n == -1)
		{
			errno = EILSEQ;
			return 0xffff;
		}
		if (n == 1)
		{
			if ((--stream->_cnt >= 0 ? (unsigned char)(*stream->_ptr++ = bytes[0]) :
				fn_0073c1e1(bytes[0], stream)) == EOF)
				return 0xffff;
			return ch;
		}
		else
		{
			if ((--stream->_cnt >= 0 ? (unsigned char)(*stream->_ptr++ = bytes[0]) :
				fn_0073c1e1(bytes[0], stream)) == EOF)
				return 0xffff;
			if ((--stream->_cnt >= 0 ? (unsigned char)(*stream->_ptr++ = bytes[1]) :
				fn_0073c1e1(bytes[1], stream)) == EOF)
				return 0xffff;
		}
		return ch;
	}
	else
		return (stream->_cnt -= 2) >= 0 ?
			(*(unsigned short*)stream->_ptr = ch, stream->_ptr += 2, ch) :
			(unsigned short)fn_0075abec(ch, stream);
}

unsigned short fn_0075a9bb(unsigned short ch, FILE* stream);

// HYPOTHESIS: the wide file-buffer caller tests the low word for failure.
// FUNCTION: STARFLEETOP 0x0075a991
unsigned short fn_0075a991(unsigned short ch, FILE* stream)
{
	fn_0073a9ef(stream);
	unsigned short result = fn_0075a9bb(ch, stream);
	fn_0073aa41(stream);
	return result;
}

void fn_0073c4e9(FILE* stream);

// HYPOTHESIS: the caller at 0x0075a991 brackets this push-back with the stream's lock.
// A text descriptor takes the character back as one or two bytes.
// FUNCTION: STARFLEETOP 0x0075a9bb
unsigned short fn_0075a9bb(unsigned short ch, FILE* stream)
{
	if (ch == 0xffff ||
		!((stream->_flag & 1) || ((stream->_flag & 0x80) && !(stream->_flag & 2))))
		return 0xffff;
	if (!stream->_base)
		fn_0073c4e9(stream);
	if (!(stream->_flag & 0x40) &&
		((stream->_file != -1 ? g_00c81a20[stream->_file >> 5] +
			(stream->_file & 31) * 36 : g_0088f5c0)[4] & 0x80))
	{
		char bytes[4];
		int n = fn_00746f7f(bytes, ch);
		if (n == -1)
		{
			errno = EILSEQ;
			return 0xffff;
		}
		if (stream->_ptr == stream->_base)
		{
			if (stream->_cnt)
				return 0xffff;
			stream->_ptr += n;
		}
		if (n == 1)
			*--stream->_ptr = bytes[0];
		else
		{
			*--stream->_ptr = bytes[1];
			*--stream->_ptr = bytes[0];
		}
		stream->_cnt += n;
		stream->_flag &= ~0x10;
		stream->_flag |= 1;
		return (unsigned short)(ch & 0xffff);
	}
	if (stream->_ptr == stream->_base)
	{
		if (stream->_cnt)
			return 0xffff;
		stream->_ptr += 2;
	}
	stream->_cnt += 2;
	stream->_flag &= ~0x10;
	stream->_flag |= 1;
	stream->_ptr -= 2;
	*(unsigned short*)stream->_ptr = (unsigned short)(ch & 0xffff);
	return *(unsigned short*)stream->_ptr;
}

unsigned short fn_0075aacb(FILE* stream);

// HYPOTHESIS: 0x0074e0e5 tests the returned word against the wide EOF sentinel.
// FUNCTION: STARFLEETOP 0x0075aaa8
unsigned short fn_0075aaa8(FILE* stream)
{
	fn_0073a9ef(stream);
	unsigned short result = fn_0075aacb(stream);
	fn_0073aa41(stream);
	return result;
}

int fn_0073c52d(FILE* stream);
int fn_00736a59(int ch, FILE* stream);
int fn_00746e39(unsigned short* dest, const char* src, size_t size);
unsigned int fn_0075ad13(FILE* stream);

// HYPOTHESIS: a missing trail byte pushes the lead byte back.
// A conversion error instead sets the illegal-sequence error.
// FUNCTION: STARFLEETOP 0x0075aacb
unsigned short fn_0075aacb(FILE* stream)
{
	if (!(stream->_flag & 0x40) &&
		((stream->_file != -1 ? g_00c81a20[stream->_file >> 5] +
			(stream->_file & 31) * 36 : g_0088f5c0)[4] & 0x80))
	{
		unsigned short value;
		char bytes[4];
		int n = 1;
		int ch = --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : fn_0073c52d(stream);
		if (ch == EOF)
			return 0xffff;
		bytes[0] = (char)ch;
		if (g_0088ebd0[(unsigned char)bytes[0]] & 0x8000)
		{
			ch = --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : fn_0073c52d(stream);
			if (ch == EOF)
			{
				fn_00736a59(bytes[0], stream);
				return 0xffff;
			}
			bytes[1] = (char)ch;
			n = 2;
		}
		if (fn_00746e39(&value, bytes, n) == -1)
		{
			errno = EILSEQ;
			return 0xffff;
		}
		return value;
	}
	else
	{
		if ((stream->_cnt -= 2) >= 0)
		{
			unsigned short value = *(unsigned short*)stream->_ptr;
			stream->_ptr += 2;
			return value;
		}
		return fn_0075ad13(stream);
	}
}

extern HANDLE g_00893048;
extern HANDLE g_00893044;

// HYPOTHESIS: both sentinel values denote handles not owned by this routine.
// FUNCTION: STARFLEETOP 0x0075abbc
void fn_0075abbc()
{
	if (g_00893048 != INVALID_HANDLE_VALUE && g_00893048 != (HANDLE)-2)
		CloseHandle(g_00893048);
	if (g_00893044 != INVALID_HANDLE_VALUE && g_00893044 != (HANDLE)-2)
		CloseHandle(g_00893044);
}

int fn_00746a39(int fd);
void fn_0073c4e9(FILE* stream);
int fn_0073c2f9(int fd, const void* buf, unsigned int count);
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: the wide flush helper accepts the first character of the
// next buffer while writing the previous one to the descriptor.
// FUNCTION: STARFLEETOP 0x0075abec
int fn_0075abec(int ch, FILE* stream)
{
	int fd = stream->_file;
	if (!(stream->_flag & 0x82) || (stream->_flag & 0x40))
	{
		stream->_flag |= 0x20;
		return 0xffff;
	}
	if (stream->_flag & 1)
	{
		stream->_cnt = 0;
		if (!(stream->_flag & 0x10))
		{
			stream->_flag |= 0x20;
			return 0xffff;
		}
		stream->_ptr = stream->_base;
		stream->_flag &= ~1;
	}
	stream->_flag &= ~0x10;
	stream->_flag |= 2;
	stream->_cnt = 0;
	int written = 0;
	int count;
	if (!(stream->_flag & 0x10c) && ((stream != stdout && stream != stderr) || !fn_00746a39(fd)))
		fn_0073c4e9(stream);
	if (stream->_flag & 0x108)
	{
		count = stream->_ptr - stream->_base;
		stream->_ptr = stream->_base + 2;
		stream->_cnt = stream->_bufsiz - 2;
		if (count > 0)
			written = fn_0073c2f9(fd, stream->_base, count);
		else if ((fd != -1 ? g_00c81a20[fd >> 5] + (fd & 31) * 36 : g_0088f5c0)[4] & 0x20)
			fn_0073c7c1(fd, 0, SEEK_END);
		*(unsigned short*)stream->_base = (unsigned short)ch;
	}
	else
	{
		count = 2;
		unsigned short value[2];
		value[0] = (unsigned short)ch;
		written = fn_0073c2f9(fd, value, count);
	}
	if (written != count)
	{
		stream->_flag |= 0x20;
		return 0xffff;
	}
	return ch & 0xffff;
}

int fn_0074096a(int fd, void* dest, unsigned int size);

// HYPOTHESIS: the descriptor table has blocks of 32 records, 36 bytes
// apiece. The caller at 0x0075aacb expects the first wide character.
// FUNCTION: STARFLEETOP 0x0075ad13
unsigned int fn_0075ad13(FILE* stream)
{
	if (!(stream->_flag & 0x83) || (stream->_flag & 0x40))
		return 0xffff;
	if (stream->_flag & 2)
	{
		stream->_flag |= 0x20;
		return 0xffff;
	}
	stream->_flag |= 1;
	if (!(stream->_flag & 0x10c))
		fn_0073c4e9(stream);
	else
		stream->_ptr = stream->_base;
	stream->_cnt = fn_0074096a(stream->_file, stream->_base, stream->_bufsiz);
	if (!stream->_cnt || stream->_cnt == 1 || stream->_cnt == -1)
	{
		stream->_flag |= stream->_cnt ? 0x20 : 0x10;
		stream->_cnt = 0;
		return 0xffff;
	}
	if (!(stream->_flag & 0x82))
	{
		int fd = stream->_file;
		unsigned char* rec = fd != -1 ? g_00c81a20[fd >> 5] + (fd & 31) * 36 : g_0088f5c0;
		if ((rec[4] & 0x82) == 0x82)
			stream->_flag |= 0x2000;
	}
	if (stream->_bufsiz == 512 && (stream->_flag & 8) && !(stream->_flag & 0x400))
		stream->_bufsiz = 4096;
	stream->_cnt -= 2;
	unsigned int value = *(unsigned short*)stream->_ptr;
	stream->_ptr += 2;
	return value;
}
