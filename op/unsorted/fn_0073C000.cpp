extern char g_0088f698[];

#include <stdlib.h>
#include <windows.h>
extern DWORD g_0088f150;
extern "C" void __cdecl _amsg_exit(int code);
void fn_0073c010(int *data);

#include <new>

#include <stdio.h>
#include <errno.h>
extern unsigned char *g_00c81a20[];
extern unsigned char g_0088f5c0[];
__int64 fn_00746d43(int fd, __int64 offset, int origin);
int fn_00746a39(int fd);
void fn_0073c4e9(FILE *stream);
int fn_0073c2f9(int fd, const void *buffer, unsigned int count);
long fn_0073c7c1(int fd, long offset, int origin);

extern int g_00c81b20;
unsigned long *fn_00737762();
void fn_007376e6(unsigned long error);
long fn_00746c80(int fd);
void fn_00746cc2(int fd);
void fn_00746d21(int fd);
int fn_0073c35e(int fd, const void *buffer, unsigned int count);

long fn_0073c826(int fd, long offset, int origin);

extern int g_00c7fee0;

__int64 fn_00746d43(int fd, __int64 offset, int origin);
int fn_0074096a(int fd, void *buffer, unsigned int count);

void fn_0073a9ef(FILE *stream);
void fn_0073aa41(FILE *stream);
__int64 fn_0073c631(FILE *stream);

__int64 fn_00746d43(int fd, __int64 offset, int origin);

int fn_0073c8c8(FILE *stream, __int64 offset, int origin);

__int64 fn_00746d43(int fd, __int64 offset, int origin);
__int64 fn_0073c631(FILE *stream);
int fn_00736d20(FILE *stream);

int fn_0073ca74(int fd);

int fn_00746c01(int fd);

__declspec(noreturn) void fn_0073c12a();
int fn_00746a21(FARPROC p);

extern LPTOP_LEVEL_EXCEPTION_FILTER g_00c7ffbc;

#include <stdarg.h>
#include <ctype.h>
#include <string.h>
extern unsigned short *g_0088ebd0;
extern int g_0088eddc;
extern char g_0088ede0;
extern void (*g_0088f138)(int, void *, const char *);
extern const unsigned char g_0088f158[], g_0088f160[];
int fn_0073a6d1(int ch, int mask);
int fn_0073d5e8(int *count, FILE *stream);
void fn_0073d5d1(int ch, FILE *stream);
int fn_0073d5b7(FILE *stream);
int fn_0073d580(int ch);
int fn_00746e39(unsigned short *out, const char *src, unsigned int count);

int fn_0073cb5b(FILE *stream, const unsigned char *format, va_list args);

// FUNCTION: STARFLEETOP 0x0073c010
void fn_0073c010(int *data)
{
	data[0x50 / 4] = (int)g_0088f698;
	data[0x14 / 4] = 1;
}

// FUNCTION: STARFLEETOP 0x0073c023
int *fn_0073c023()
{
	DWORD error = GetLastError();
	int *data = (int *)TlsGetValue(g_0088f150);
	if (!data) {
		data = (int *)calloc(1, 0x74);
		if (data && TlsSetValue(g_0088f150, data)) {
			fn_0073c010(data);
			data[0] = GetCurrentThreadId();
			data[1] = -1;
		} else {
			_amsg_exit(16);
		}
	}
	SetLastError(error);
	return data;
}

// FUNCTION: STARFLEETOP 0x0073c08a
void fn_0073c08a(int *data)
{
	if (g_0088f150 != TLS_OUT_OF_INDEXES) {
		if (!data)
			data = (int *)TlsGetValue(g_0088f150);
		if (data) {
			if (data[9])
				::operator delete((void *)data[9]);
			if (data[10])
				::operator delete((void *)data[10]);
			if (data[12])
				::operator delete((void *)data[12]);
			if (data[14])
				::operator delete((void *)data[14]);
			if (data[16])
				::operator delete((void *)data[16]);
			if (data[17])
				::operator delete((void *)data[17]);
			if ((char *)data[20] != g_0088f698)
				::operator delete((void *)data[20]);
			::operator delete(data);
		}
		TlsSetValue(g_0088f150, 0);
	}
}

// FUNCTION: STARFLEETOP 0x0073c1e1
int fn_0073c1e1(int ch, FILE *stream)
{
	int fd = stream->_file;
	if (!(stream->_flag & 0x82) || (stream->_flag & 0x40)) {
		stream->_flag |= _IOERR;
		return EOF;
	}
	if (stream->_flag & _IOREAD) {
		stream->_cnt = 0;
		if (!(stream->_flag & _IOEOF)) {
			stream->_flag |= _IOERR;
			return EOF;
		}
		stream->_ptr = stream->_base;
		stream->_flag &= ~_IOREAD;
	}
	stream->_cnt = 0;
	int written = 0;
	stream->_flag &= ~_IOEOF;
	stream->_flag |= _IOWRT;
	if (!(stream->_flag & 0x10c) &&
			((stream != stdout && stream != stderr) || !fn_00746a39(fd)))
		fn_0073c4e9(stream);
	int count;
	if (stream->_flag & 0x108) {
		count = stream->_ptr - stream->_base;
		stream->_ptr = stream->_base + 1;
		stream->_cnt = stream->_bufsiz - 1;
		if (count > 0) {
			written = fn_0073c2f9(fd, stream->_base, count);
		} else {
			unsigned char *entry = fd != -1 ? g_00c81a20[fd >> 5] + 36 * (fd & 31) : g_0088f5c0;
			if (entry[4] & 0x20)
				fn_0073c7c1(fd, 0, SEEK_END);
		}
		*stream->_base = (char)ch;
	} else {
		count = 1;
		written = fn_0073c2f9(fd, &ch, 1);
	}
	if (written != count) {
		stream->_flag |= _IOERR;
		return EOF;
	}
	return ch & 0xff;
}

// FUNCTION: STARFLEETOP 0x0073c2f9
int fn_0073c2f9(int fd, const void *buffer, unsigned int count)
{
	if ((unsigned int)fd < (unsigned int)g_00c81b20 &&
			(g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 1)) {
		fn_00746cc2(fd);
		int result = fn_0073c35e(fd, buffer, count);
		fn_00746d21(fd);
		return result;
	}
	errno = EBADF;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x0073c35e
int fn_0073c35e(int fd, const void *buffer, unsigned int count)
{
	int total = 0;
	int extra = 0;

	DWORD written;
	int result, offset;
	unsigned char **page;
	if (!count) {
		result = 0;
		goto done;
	}
	page = &g_00c81a20[fd >> 5];
	offset = 36 * (fd & 31);
	if ((*page)[offset + 4] & 0x20)
		fn_0073c826(fd, 0, FILE_END);
	if ((*page)[offset + 4] & 0x80) {
		const char *src = (const char *)buffer;
		fd = 0;
		while ((unsigned int)(src - (const char *)buffer) < count) {
			char text[1025];
			char *dst = text;
			do {
				if ((unsigned int)(src - (const char *)buffer) >= count) break;
				char c = *src++;
				if (c == '\n') {
					++extra;
					*dst++ = '\r';
				}
				*dst++ = c;
			} while (dst - text < 1024);
			if (!WriteFile(*(HANDLE *)(*page + offset), text, dst - text, &written, 0)) {
				fd = GetLastError();
				break;
			}
			total += written;
			if ((int)written < dst - text)
				break;
		}
	} else if (WriteFile(*(HANDLE *)(*page + offset), buffer, count, &written, 0)) {
		total = written;
		fd = 0;
	} else {
		fd = GetLastError();
	}
	if (!total) {
	if (fd) {
		if (fd == ERROR_ACCESS_DENIED) {
			errno = EBADF;
			*fn_00737762() = fd;
		} else {
			fn_007376e6(fd);
		}
		result = -1;
	} else {
		if (((*page)[offset + 4] & 0x40) && *(const char *)buffer == 0x1a) {
			result = 0;
			goto done;
		}
		errno = ENOSPC;
		*fn_00737762() = 0;
		result = -1;
	}
	} else result = total - extra;
done:
	return result;
}

// FUNCTION: STARFLEETOP 0x0073c4e9
void fn_0073c4e9(FILE *stream)
{
	++g_00c7fee0;
	if ((stream->_base = (char *)malloc(4096)) != 0) {
		stream->_flag |= _IOMYBUF;
		stream->_bufsiz = 4096;
	} else {
		stream->_flag |= _IONBF;
		stream->_base = (char *)&stream->_charbuf;
		stream->_bufsiz = 2;
	}
	stream->_ptr = stream->_base;
	stream->_cnt = 0;
}

// FUNCTION: STARFLEETOP 0x0073c52d
int fn_0073c52d(FILE *stream)
{
	if (!(stream->_flag & 0x83) || (stream->_flag & 0x40))
		return EOF;
	if (stream->_flag & _IOWRT) {
		stream->_flag |= _IOERR;
		return EOF;
	}
	stream->_flag |= _IOREAD;
	if (!(stream->_flag & 0x10c))
		fn_0073c4e9(stream);
	else
		stream->_ptr = stream->_base;
	stream->_cnt = fn_0074096a(stream->_file, stream->_base, stream->_bufsiz);
	if (stream->_cnt == 0 || stream->_cnt == -1) {
		stream->_flag |= stream->_cnt ? _IOERR : _IOEOF;
		stream->_cnt = 0;
		return EOF;
	}
	if (!(stream->_flag & 0x82)) {
		int fd = stream->_file;
		unsigned char *entry = fd != -1 ? g_00c81a20[fd >> 5] + 36 * (fd & 31) : g_0088f5c0;
		if ((entry[4] & 0x82) == 0x82)
			stream->_flag |= 0x2000;
	}
	if (stream->_bufsiz == 512 && (stream->_flag & _IOMYBUF) && !(stream->_flag & 0x400))
		stream->_bufsiz = 4096;
	--stream->_cnt;
	return (unsigned char)*stream->_ptr++;
}

// FUNCTION: STARFLEETOP 0x0073c609
__int64 fn_0073c609(FILE *stream)
{
	fn_0073a9ef(stream);
	__int64 pos = fn_0073c631(stream);
	fn_0073aa41(stream);
	return pos;
}

// FUNCTION: STARFLEETOP 0x0073c631
__int64 fn_0073c631(FILE *stream)
{
	int fd = stream->_file;
	if (stream->_cnt < 0)
		stream->_cnt = 0;
	__int64 position = fn_00746d43(fd, 0, SEEK_CUR);
	if (position < 0)
		return -1;
	if (!(stream->_flag & 0x108))
		return position - stream->_cnt;
	unsigned int offset = stream->_ptr - stream->_base;
	if (stream->_flag & (_IOREAD | _IOWRT)) {
		if (g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 0x80) {
			for (char *p = stream->_base; p < stream->_ptr; p++) {
				if (*p == '\n')
					++offset;
			}
		}
	} else if (!(stream->_flag & _IORW)) {
		errno = EINVAL;
		return -1;
	}
	if (!position)
		return offset;
	if (stream->_flag & _IOREAD) {
		if (stream->_cnt == 0) {
			offset = 0;
		} else {
			unsigned int count = stream->_ptr - stream->_base + stream->_cnt;
			if (g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 0x80) {
				if (fn_00746d43(fd, 0, SEEK_END) == position) {
					char *end = stream->_base + count;
					for (char *p = stream->_base; p < end; p++) {
						if (*p == '\n')
							++count;
					}
					if (stream->_flag & 0x2000)
						++count;
				} else {
					fn_00746d43(fd, position, SEEK_SET);
					if (count <= 512 && (stream->_flag & _IOMYBUF) && !(stream->_flag & 0x400))
						count = 512;
					else
						count = stream->_bufsiz;
					if (g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 4)
						++count;
				}
			}
			position -= count;
		}
	}
	return position + offset;
}

// FUNCTION: STARFLEETOP 0x0073c7c1
long fn_0073c7c1(int fd, long offset, int origin)
{
	if ((unsigned int)fd < (unsigned int)g_00c81b20 &&
			(g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 1)) {
		fn_00746cc2(fd);
		long result = fn_0073c826(fd, offset, origin);
		fn_00746d21(fd);
		return result;
	}
	errno = EBADF;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x0073c826
long fn_0073c826(int fd, long offset, int origin)
{
	HANDLE file = (HANDLE)fn_00746c80(fd);
	if (file == INVALID_HANDLE_VALUE) {
		errno = EBADF;
		return -1;
	}
	DWORD pos = SetFilePointer(file, offset, 0, origin);
	DWORD error = pos == (DWORD)-1 ? GetLastError() : 0;
	if (error) {
		fn_007376e6(error);
		return -1;
	}
	g_00c81a20[fd >> 5][36 * (fd & 31) + 4] &= ~2;
	return pos;
}

// FUNCTION: STARFLEETOP 0x0073c899
int fn_0073c899(FILE *stream, __int64 offset, int origin)
{
	fn_0073a9ef(stream);
	int result = fn_0073c8c8(stream, offset, origin);
	fn_0073aa41(stream);
	return result;
}

// FUNCTION: STARFLEETOP 0x0073c8c8
int fn_0073c8c8(FILE *stream, __int64 offset, int origin)
{
	if (!(stream->_flag & 0x83) ||
			(origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END)) {
		errno = EINVAL;
		return -1;
	}
	stream->_flag &= ~_IOEOF;
	if (origin == SEEK_CUR) {
		offset += fn_0073c631(stream);
		origin = SEEK_SET;
	}
	fn_00736d20(stream);
	if (stream->_flag & _IORW)
		stream->_flag &= ~(_IOREAD | _IOWRT);
	else if ((stream->_flag & _IOREAD) && (stream->_flag & _IOMYBUF) && !(stream->_flag & 0x400))
		stream->_bufsiz = 512;
	return fn_00746d43(stream->_file, offset, origin) == -1 ? -1 : 0;
}

// FUNCTION: STARFLEETOP 0x0073c984
int fn_0073c984(int fd)
{
	if ((unsigned int)fd < (unsigned int)g_00c81b20 &&
			(g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 1)) {
		fn_00746cc2(fd);
		int result;
		if (g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 1) {
			result = !FlushFileBuffers((HANDLE)fn_00746c80(fd)) ? GetLastError() : 0;
			if (result) {
				*fn_00737762() = result;
				errno = EBADF;
				result = -1;
			}
		} else {
			errno = EBADF;
			result = -1;
		}
		fn_00746d21(fd);
		return result;
	}
	errno = EBADF;
	return -1;
}

// FUNCTION: STARFLEETOP 0x0073ca17
int fn_0073ca17(int fd)
{
	if ((unsigned int)fd < (unsigned int)g_00c81b20 &&
			(g_00c81a20[fd >> 5][36 * (fd & 31) + 4] & 1)) {
		fn_00746cc2(fd);
		int result = fn_0073ca74(fd);
		fn_00746d21(fd);
		return result;
	}
	errno = EBADF;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x0073ca74
int fn_0073ca74(int fd)
{
	DWORD error;
	if ((HANDLE)fn_00746c80(fd) != INVALID_HANDLE_VALUE &&
			((fd != 1 && fd != 2) || fn_00746c80(1) != fn_00746c80(2)) &&
			!CloseHandle((HANDLE)fn_00746c80(fd)))
		error = GetLastError();
	else
		error = 0;
	fn_00746c01(fd);
	g_00c81a20[fd >> 5][36 * (fd & 31) + 4] = 0;
	if (error) {
		fn_007376e6(error);
		return -1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073caf7
LONG WINAPI fn_0073caf7(EXCEPTION_POINTERS *info)
{
	EXCEPTION_RECORD *record = info->ExceptionRecord;
	if (record->ExceptionCode == 0xe06d7363 && record->NumberParameters == 3 &&
			record->ExceptionInformation[0] == 0x19930520)
		fn_0073c12a();
	if (g_00c7ffbc && fn_00746a21((FARPROC)g_00c7ffbc))
		return g_00c7ffbc(info);
	return EXCEPTION_CONTINUE_SEARCH;
}

// FUNCTION: STARFLEETOP 0x0073cb4e
void fn_0073cb4e()
{
	SetUnhandledExceptionFilter(g_00c7ffbc);
}
