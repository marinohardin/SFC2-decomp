// Unit:      unsorted/fn_0073E000.cpp
// Functions: 0x0073e046 to 0x0073eef6, 36 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>

int fn_00746a39(int fd);
extern int g_00c7fee0;
extern char* g_00c7ffc0[2];

// HYPOTHESIS: temporarily buffer terminal output on stdout and stderr.
// 0x0073e2e0 removes the temporary buffer after the formatted write.
// FUNCTION: STARFLEETOP 0x0073e253
int fn_0073e253(FILE* stream)
{
	if (!fn_00746a39(stream->_file))
		return 0;
	int index;
	if (stream == stdout)
		index = 0;
	else if (stream == stderr)
		index = 1;
	else
		return 0;
	++g_00c7fee0;
	if (stream->_flag & 0x10c)
		return 0;
	if (!g_00c7ffc0[index] && !(g_00c7ffc0[index] = (char*)malloc(4096)))
	{
		stream->_ptr = stream->_base = (char*)&stream->_charbuf;
		stream->_cnt = stream->_bufsiz = 2;
	}
	else
	{
		stream->_ptr = stream->_base = g_00c7ffc0[index];
		stream->_cnt = stream->_bufsiz = 4096;
	}
	stream->_flag |= 0x1102;
	return 1;
}

int fn_00736d20(FILE* stream);

// HYPOTHESIS: 0x1000 marks a temporary buffer installed by 0x0073e253.
// FUNCTION: STARFLEETOP 0x0073e2e0
void fn_0073e2e0(int temporary, FILE* stream)
{
	if (temporary && (stream->_flag & 0x1000))
	{
		fn_00736d20(stream);
		stream->_flag &= ~0x1100;
		stream->_bufsiz = 0;
		stream->_ptr = 0;
		stream->_base = 0;
	}
}

#include <fcntl.h>

extern int g_00c8023c;
int fn_007475f9(const char* name, int flags, int share, ...);

// HYPOTHESIS: parse an fopen mode, stopping at the first unrecognized
// or duplicate modifier. The shared open helper receives the file mode 0644.
// FUNCTION: STARFLEETOP 0x0073e30a
FILE* fn_0073e30a(const char* name, const char* mode, int share, FILE* stream)
{
	int flags;
	int state = g_00c8023c;
	int commit = 0;
	int access = 0;
	switch (*mode)
	{
	case 'r':
		flags = _O_RDONLY;
		state |= 1;
		break;
	case 'w':
		flags = _O_WRONLY | _O_CREAT | _O_TRUNC;
		state |= 2;
		break;
	case 'a':
		flags = _O_WRONLY | _O_CREAT | _O_APPEND;
		state |= 2;
		break;
	default:
		return 0;
	}
	int more = 1;
	while (*++mode && more)
	{
		switch (*mode)
		{
		case '+':
			if (flags & _O_RDWR)
				more = 0;
			else
			{
				flags = (flags & ~_O_WRONLY) | _O_RDWR;
				state = (state & ~3) | 0x80;
			}
			break;
		case 't':
			if (flags & (_O_BINARY | _O_TEXT))
				more = 0;
			else
				flags |= _O_TEXT;
			break;
		case 'b':
			if (flags & (_O_BINARY | _O_TEXT))
				more = 0;
			else
				flags |= _O_BINARY;
			break;
		case 'c':
			if (commit)
				more = 0;
			else
			{
				commit = 1;
				state |= 0x4000;
			}
			break;
		case 'n':
			if (commit)
				more = 0;
			else
			{
				commit = 1;
				state &= ~0x4000;
			}
			break;
		case 'S':
			if (access)
				more = 0;
			else
			{
				access = 1;
				flags |= _O_SEQUENTIAL;
			}
			break;
		case 'R':
			if (access)
				more = 0;
			else
			{
				access = 1;
				flags |= _O_RANDOM;
			}
			break;
		case 'T':
			if (flags & _O_SHORT_LIVED)
				more = 0;
			else
				flags |= _O_SHORT_LIVED;
			break;
		case 'D':
			if (flags & _O_TEMPORARY)
				more = 0;
			else
				flags |= _O_TEMPORARY;
			break;
		default:
			more = 0;
		}
	}
	int fd = fn_007475f9(name, flags, share, 0644);
	if (fd < 0)
		return 0;
	++g_00c7fee0;
	stream->_flag = state;
	stream->_cnt = 0;
	stream->_ptr = 0;
	stream->_base = 0;
	stream->_tmpfname = 0;
	stream->_file = fd;
	return stream;
}

#include <windows.h>

extern FILE** g_00c81d60;
extern int g_00c82d80;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0073aa1e(int index, FILE* stream);
void fn_0073aa70(int index, FILE* stream);

// HYPOTHESIS: 0x00738166 needs a locked FILE. New entries carry their
// own critical section directly after the 32-byte stream.
// FUNCTION: STARFLEETOP 0x0073e47a
FILE* fn_0073e47a()
{
	FILE* stream = 0;
	fn_0073b130(2);
	for (int i = 0; i < g_00c82d80; ++i)
	{
		if (g_00c81d60[i])
		{
			if (!(g_00c81d60[i]->_flag & 0x83))
			{
				fn_0073aa1e(i, g_00c81d60[i]);
				if (g_00c81d60[i]->_flag & 0x83)
				{
					fn_0073aa70(i, g_00c81d60[i]);
					continue;
				}
				stream = g_00c81d60[i];
				break;
			}
		}
		else
		{
			g_00c81d60[i] = (FILE*)malloc(sizeof(FILE) + sizeof(CRITICAL_SECTION));
			if (g_00c81d60[i])
			{
				InitializeCriticalSection((CRITICAL_SECTION*)(g_00c81d60[i] + 1));
				EnterCriticalSection((CRITICAL_SECTION*)(g_00c81d60[i] + 1));
				stream = g_00c81d60[i];
			}
			break;
		}
	}
	if (stream)
	{
		stream->_file = -1;
		stream->_cnt = 0;
		stream->_flag = 0;
		stream->_base = 0;
		stream->_ptr = 0;
		stream->_tmpfname = 0;
	}
	fn_0073b191(2);
	return stream;
}
