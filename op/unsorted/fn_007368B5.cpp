// Unit:      unsorted/fn_007368B5.cpp
// Functions: 0x007368b5 to 0x00736fd6, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream);

// FUNCTION: STARFLEETOP 0x007368e5
extern "C" size_t __cdecl fwrite(const void* buffer, size_t size, size_t count, FILE* stream)
{
	fn_0073a9ef(stream);
	size_t written = fn_00736914(buffer, size, count, stream);
	fn_0073aa41(stream);
	return written;
}

#include <string.h>

int fn_00736d20(FILE* stream);
int fn_0073c2f9(int fd, const void* buf, unsigned int count);
int fn_0073c1e1(int ch, FILE* stream);

// HYPOTHESIS: the unlocked writer called by fwrite. It reports whole
// items even after a direct write transfers only part of the block.
// FUNCTION: STARFLEETOP 0x00736914
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream)
{
	size_t total = size * count;
	const char* src = (const char*)buffer;
	size_t remaining = total;
	if (!remaining)
		return 0;
	size_t block = (stream->_flag & 0x10c) ? stream->_bufsiz : 4096;
	while (remaining)
	{
		if ((stream->_flag & 0x108) && stream->_cnt)
		{
			size_t n = remaining < (size_t)stream->_cnt ? remaining : stream->_cnt;
			memcpy(stream->_ptr, src, n);
			stream->_cnt -= n;
			stream->_ptr += n;
			remaining -= n;
			src += n;
		}
		else if (remaining >= block)
		{
			if ((stream->_flag & 0x108) && fn_00736d20(stream))
				return (total - remaining) / size;
			size_t n = block ? remaining - remaining % block : remaining;
			int written = fn_0073c2f9(stream->_file, src, n);
			if (written != -1)
			{
				src += written;
				remaining -= written;
				if ((size_t)written >= n)
					continue;
			}
			stream->_flag |= 0x20;
			return (total - remaining) / size;
		}
		else
		{
			if (fn_0073c1e1(*src, stream) == EOF)
				return (total - remaining) / size;
			++src;
			--remaining;
			block = stream->_bufsiz;
			if ((int)block <= 0)
				block = 1;
		}
	}
	return count;
}

// 0x0040350a uses the low byte on success and tests against EOF.
// FUNCTION: STARFLEETOP 0x00736a1e
int fn_00736a1e(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)(*stream->_ptr++ = (char)ch)
		: fn_0073c1e1(ch, stream);
	fn_0073aa41(stream);
	return result;
}

int fn_00736a82(int ch, FILE* stream);

// FUNCTION: STARFLEETOP 0x00736a59
int fn_00736a59(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = fn_00736a82(ch, stream);
	fn_0073aa41(stream);
	return result;
}

void fn_0073c4e9(FILE* stream);

// HYPOTHESIS: unlocked byte pushback for 0x00736a59. A string stream can
// only back up over the same byte, since its input may be read-only.
// FUNCTION: STARFLEETOP 0x00736a82
int fn_00736a82(int ch, FILE* stream)
{
	if (ch == EOF || !(stream->_flag & 1) && (!(stream->_flag & 0x80) || stream->_flag & 2))
		return EOF;
	if (!stream->_base)
		fn_0073c4e9(stream);
	if (stream->_ptr == stream->_base)
	{
		if (stream->_cnt)
			return EOF;
		++stream->_ptr;
	}
	if (stream->_flag & 0x40)
	{
		if (*--stream->_ptr != (char)ch)
		{
			++stream->_ptr;
			return EOF;
		}
	}
	else
		*--stream->_ptr = (char)ch;
	++stream->_cnt;
	stream->_flag &= ~0x10;
	stream->_flag |= 1;
	return ch & 0xff;
}

__int64 fn_0073c609(FILE* stream);

// HYPOTHESIS: a 64-bit file position, with all bits set on failure.
// FUNCTION: STARFLEETOP 0x00736b21
int fn_00736b21(FILE* stream, fpos_t* position)
{
	*position = fn_0073c609(stream);
	return *position == -1 ? -1 : 0;
}

int fn_00736b6f(FILE* stream, long offset, int origin);

// FUNCTION: STARFLEETOP 0x00736b43
extern "C" int __cdecl fseek(FILE* stream, long offset, int origin)
{
	fn_0073a9ef(stream);
	int result = fn_00736b6f(stream, offset, origin);
	fn_0073aa41(stream);
	return result;
}

#include <errno.h>

int fn_0073c52d(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736af0
extern "C" int __cdecl fgetc(FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)*stream->_ptr++
		: fn_0073c52d(stream);
	fn_0073aa41(stream);
	return result;
}

long fn_00739bad(FILE* stream);
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: the unlocked fseek path resolves relative seeks before flushing.
// FUNCTION: STARFLEETOP 0x00736b6f
int fn_00736b6f(FILE* stream, long offset, int origin)
{
	if (!(stream->_flag & 0x83) || (origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END))
	{
		errno = EINVAL;
		return -1;
	}
	stream->_flag &= ~0x10;
	if (origin == SEEK_CUR)
	{
		offset += fn_00739bad(stream);
		origin = SEEK_SET;
	}
	fn_00736d20(stream);
	if (stream->_flag & 0x80)
		stream->_flag &= ~3;
	else if ((stream->_flag & 1) && (stream->_flag & 8) && !(stream->_flag & 0x400))
		stream->_bufsiz = 512;
	return fn_0073c7c1(stream->_file, offset, origin) == -1 ? -1 : 0;
}

// HYPOTHESIS: the two words read through the second argument hold a file position.
int fn_0073c899(FILE* stream, __int64 offset, int origin);

// FUNCTION: STARFLEETOP 0x00736bfc
int fn_00736bfc(FILE* stream, const fpos_t* position)
{
	return fn_0073c899(stream, *position, SEEK_SET);
}

#include <stdlib.h>

void fn_0073c959(FILE* stream);
extern int g_00c7fee0;

// HYPOTHESIS: 0x0074e321 passes the buffer and mode to setvbuf.
// An unbuffered stream uses the two-byte buffer inside the FILE.
// FUNCTION: STARFLEETOP 0x00736c14
int fn_00736c14(FILE* stream, char* buffer, int mode, unsigned int size)
{
	int result = 0;
	if (mode != _IONBF && (size < 2 || size > 0x7fffffff || (mode != _IOFBF && mode != _IOLBF)))
		return -1;
	size &= ~1;
	fn_0073a9ef(stream);
	fn_00736d20(stream);
	fn_0073c959(stream);
	stream->_flag &= ~0x3d0c;
	if (mode & _IONBF)
	{
		stream->_flag |= _IONBF;
		buffer = (char*)&stream->_charbuf;
		size = 2;
	}
	else if (!buffer)
	{
		buffer = (char*)malloc(size);
		if (!buffer)
		{
			++g_00c7fee0;
			result = -1;
		}
		else
			stream->_flag |= 0x408;
	}
	else
		stream->_flag |= 0x500;
	if (!result)
	{
		stream->_cnt = 0;
		stream->_bufsiz = size;
		stream->_ptr = stream->_base = buffer;
	}
	fn_0073aa41(stream);
	return result;
}

int fn_00736d85(int mode);
int fn_00736cf2(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736cc3
extern "C" int __cdecl fflush(FILE* stream)
{
	if (!stream)
		return fn_00736d85(0);
	fn_0073a9ef(stream);
	int result = fn_00736cf2(stream);
	fn_0073aa41(stream);
	return result;
}

int fn_0073c984(int fd);

// HYPOTHESIS: the extra flush at 0x4000 commits the stream's descriptor.
// FUNCTION: STARFLEETOP 0x00736cf2
int fn_00736cf2(FILE* stream)
{
	if (fn_00736d20(stream))
		return EOF;
	if (stream->_flag & 0x4000)
		return fn_0073c984(stream->_file) ? EOF : 0;
	return 0;
}

// HYPOTHESIS: flush a buffered writer and reset the buffer even on a short write.
// FUNCTION: STARFLEETOP 0x00736d20
int fn_00736d20(FILE* stream)
{
	int result = 0;
	if ((stream->_flag & 3) == 2 && (stream->_flag & 0x108))
	{
		int length = stream->_ptr - stream->_base;
		if (length > 0)
		{
			if (fn_0073c2f9(stream->_file, stream->_base, length) == length)
			{
				if (stream->_flag & 0x80)
					stream->_flag &= ~2;
			}
			else
			{
				stream->_flag |= 0x20;
				result = EOF;
			}
		}
	}
	stream->_ptr = stream->_base;
	stream->_cnt = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x00736d7c
int fn_00736d7c()
{
	return fn_00736d85(1);
}

extern FILE** g_00c81d60;
extern int g_00c82d80;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0073aa1e(int index, FILE* stream);
void fn_0073aa70(int index, FILE* stream);

// HYPOTHESIS: 0x00736cc3 passes zero for fflush(NULL). 0x00736d7c
// requests a count instead. Recheck the stream after locking it.
// FUNCTION: STARFLEETOP 0x00736d85
int fn_00736d85(int all)
{
	int count = 0;
	int error = 0;
	fn_0073b130(2);
	for (int i = 0; i < g_00c82d80; ++i)
	{
		if (!g_00c81d60[i] || !(g_00c81d60[i]->_flag & 0x83))
			continue;
		fn_0073aa1e(i, g_00c81d60[i]);
		if (g_00c81d60[i]->_flag & 0x83)
		{
			if (all == 1)
			{
				if (fn_00736cf2(g_00c81d60[i]) != EOF)
					++count;
			}
			else if (!all && (g_00c81d60[i]->_flag & 2) && fn_00736cf2(g_00c81d60[i]) == EOF)
				error = EOF;
		}
		fn_0073aa70(i, g_00c81d60[i]);
	}
	fn_0073b191(2);
	return all == 1 ? count : error;
}
