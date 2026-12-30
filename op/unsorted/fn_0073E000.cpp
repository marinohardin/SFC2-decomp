// Unit:      unsorted/fn_0073E000.cpp
// Functions: 0x0073e046 to 0x0073eef6, 36 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>

int fn_00746a39(int fd);
extern int g_00c7fee0;
extern char* g_00c7ffc0[2];

// The runtime library's own assembly: helpers of the x87 math routines.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e059
void fn_0073e059()
{
	__asm
	{
		mov byte ptr [ebp - 90h], 1
		or cl, cl
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e063
void fn_0073e063()
{
	__asm
	{
		or cl, cl
		je done
		fchs
	done:
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e070
void fn_0073e070()
{
	__asm
	{
		fld st(0)
		frndint
		fsubr st(1), st(0)
		fxch st(1)
		fchs
		f2xm1
		fld1
		faddp st(1), st(0)
		fscale
		fstp st(1)
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e085
void fn_0073e085( unsigned int control )
{
	__asm
	{
		mov edx, dword ptr [esp + 4]
		and edx, 300h
		or edx, 7fh
		mov word ptr [esp + 6], dx
		fldcw word ptr [esp + 6]
		ret
	}
}

extern double g_007bbec0;

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e09c
void fn_0073e09c()
{
	__asm
	{
		test eax, 80000h
		je quiet
		mov eax, 7
		ret
	quiet:
		fadd qword ptr [g_007bbec0]
		mov eax, 1
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e0f8
void fn_0073e0f8()
{
	__asm
	{
		mov eax, dword ptr [esp + 8]
		and eax, 7ff00000h
		cmp eax, 7ff00000h
		je special
		ret
	special:
		mov eax, dword ptr [esp + 8]
		ret
	}
}

// MATCH-ONLY: the last two bytes are a short jump to 0x0073e16d, inside 0x0073e159.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e145
void fn_0073e145()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		mov eax, dword ptr [esp + 4]
		add esp, 8
		and eax, 7ff00000h
		_emit 0EBh
		_emit 14h
	}
}

extern "C" void _startOneArgErrorHandling();
void fn_0073e200();
extern double g_007bbed4;
extern double g_007bbedc;
extern double g_007bbee4;
extern double g_007bbeec;
extern double g_007bbef4;
extern double g_007bbefc;

// Checks the result of a math routine in st0 for underflow, overflow and precision loss, then
// restores the control word the routine saved on the stack.
// MATCH-ONLY: the emitted bytes are "and ax, 20h" with an 8-bit constant; the inline assembler
// picks the form with a 16-bit one.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e159
void fn_0073e159()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		mov eax, dword ptr [esp + 4]
		add esp, 8
		and eax, 7ff00000h
		je tiny
		cmp eax, 7ff00000h
		je large
		mov ax, word ptr [esp]
		cmp ax, 27fh
		je leaving
		_emit 66h
		_emit 83h
		_emit 0E0h
		_emit 20h
		jne restore
		fstsw ax
		_emit 66h
		_emit 83h
		_emit 0E0h
		_emit 20h
		je restore
		mov eax, 8
	failed:
		cmp edx, 1dh
		je twoArguments
		call _startOneArgErrorHandling
		pop edx
		ret
	twoArguments:
		call fn_0073e200
		pop edx
		ret
	restore:
		fldcw word ptr [esp]
	leaving:
		pop edx
		ret
	tiny:
		fld qword ptr [g_007bbeec]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bbedc]
		fstsw ax
		sahf
		mov eax, 4
		jae failed
		fmul qword ptr [g_007bbefc]
		jmp failed
	large:
		fld qword ptr [g_007bbee4]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bbed4]
		fstsw ax
		sahf
		mov eax, 3
		jbe failed
		fmul qword ptr [g_007bbef4]
		jmp failed
	}
}

// MATCH-ONLY: the last two bytes are a short jump to 0x0073e220, inside 0x0073e217.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e200
void fn_0073e200()
{
	__asm
	{
		push ebp
		mov ebp, esp
		add esp, -20h
		mov dword ptr [ebp - 20h], eax
		mov eax, dword ptr [ebp + 18h]
		mov dword ptr [ebp - 10h], eax
		mov eax, dword ptr [ebp + 1ch]
		mov dword ptr [ebp - 0ch], eax
		_emit 0EBh
		_emit 09h
	}
}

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

#include <string.h>

// HYPOTHESIS: the table at 0x0088f2b0 has a 12-byte stride. The first
// word addresses a category name, the second its locale string, and
// the final word the initializer called at 0x0073e859.
struct fn_0073e788_Category
{
	const char* field_0;
	char* field_4;
	int (__cdecl *field_8)();
};

extern fn_0073e788_Category g_0088f2b0[];
extern int g_00c81d48;
extern volatile long g_00c81d4c;
char* fn_007484d0(const char* text, const char* delimiters);
char* fn_0073e95c(const char* spec, char* out, unsigned short* ids, unsigned int* page, int category);
char* fn_0073e788(int category, const char* spec);
char* fn_0073e8a3();

// HYPOTHESIS: a category of zero selects the whole locale. A malformed
// LC_* list unlocks early. Successful list changes query the collector.
// FUNCTION: STARFLEETOP 0x0073e542
char* fn_0073e542(int category, const char* spec)
{
	if (category < 0 || category > 5)
		return 0;
	fn_0073b130(19);
	++g_00c81d48;
	while (g_00c81d4c)
		Sleep(1);
	char* result;
	if (category)
		result = spec ? fn_0073e788(category, spec) : g_0088f2b0[category].field_4;
	else
	{
		char name[132];
		int complete = 1;
		int count = 0;
		if (spec)
		{
			if (spec[0] == 'L' && spec[1] == 'C' && spec[2] == '_')
			{
				const char* cursor = spec;
				do
				{
					char* value = fn_007484d0(cursor, "=;");
					size_t namelen;
					if (!value || !(namelen = value - cursor) || *value == ';')
					{
						fn_0073b191(19);
						--g_00c81d48;
						return 0;
					}
					int i;
					for (i = 1; i <= 5; ++i)
						if (!strncmp(g_0088f2b0[i].field_0, cursor, namelen) &&
							namelen == strlen(g_0088f2b0[i].field_0))
							break;
					++value;
					size_t length = strcspn(value, ";");
					if (!length && *value != ';')
					{
						fn_0073b191(19);
						--g_00c81d48;
						return 0;
					}
					if (i <= 5)
					{
						strncpy(name, value, length);
						name[length] = 0;
						if (fn_0073e788(i, name))
							++count;
					}
					cursor = value + length;
				} while (*cursor && *++cursor);
				if (!count)
					result = 0;
				else
					result = fn_0073e8a3();
			}
			else if ((result = fn_0073e95c(spec, name, 0, 0, 0)) != 0)
			{
				for (int i = 0; i <= 5; ++i)
				{
					if (!i)
						continue;
					if (!strcmp(name, g_0088f2b0[i].field_4) || fn_0073e788(i, name))
						++count;
					else
						complete = 0;
				}
				if (complete)
				{
					result = fn_0073e8a3();
					free(g_0088f2b0[0].field_4);
					g_0088f2b0[0].field_4 = 0;
				}
				else if (!count)
					result = 0;
				else
					result = fn_0073e8a3();
			}
		}
		else
			result = fn_0073e8a3();
	}
	fn_0073b191(19);
	--g_00c81d48;
	return result;
}

extern char g_0088f1a0[];
extern unsigned long g_00c7ffd4[];
extern unsigned short g_00c8025c[][3];
extern unsigned int g_00c7ffec;
extern unsigned int g_00c7fff0;

// HYPOTHESIS: the old six-byte ID is saved on entry. The failure arm
// restores the name, handle and character page, but does not copy it back.
// FUNCTION: STARFLEETOP 0x0073e788
char* fn_0073e788(int category, const char* spec)
{
	char name[132];
	unsigned short ids[3];
	unsigned int page;
	if (!fn_0073e95c(spec, name, ids, &page, category))
		return 0;
	char* value = (char*)malloc(strlen(name) + 1);
	if (!value)
		return 0;
	char* previous = g_0088f2b0[category].field_4;
	unsigned long oldHandle = g_00c7ffd4[category];
	unsigned short oldIds[3];
	memcpy(oldIds, g_00c8025c[category], 6);
	unsigned int oldPage = g_00c7ffec;
	g_0088f2b0[category].field_4 = strcpy(value, name);
	g_00c7ffd4[category] = ids[0];
	memcpy(g_00c8025c[category], ids, 6);
	if (category == 2)
		g_00c7ffec = page;
	if (category == 1)
		g_00c7fff0 = page;
	if (g_0088f2b0[category].field_8())
	{
		g_0088f2b0[category].field_4 = previous;
		free(value);
		g_00c7ffd4[category] = oldHandle;
		g_00c7ffec = oldPage;
		return 0;
	}
	if (previous != g_0088f1a0)
		free(previous);
	return g_0088f2b0[category].field_4;
}

extern char g_0088f228[];
extern char g_0088f1a4[];
extern unsigned short g_00c7ffc8[3];
extern unsigned int g_00c7ffd0;
int fn_0073ea9c(char* out, const char* spec);
int fn_0074850a(const char* in, unsigned short* ids, char* out);
void fn_0073eb68(char* out, const char* parts);

void fn_0073ea77(char* dest, int count, ...);

// HYPOTHESIS: six three-word category entries start at 0x0088f2b0.
// The second word of LC_ALL holds temporary storage. Each later entry
// begins with a verified LC_* name and the address of its locale string.
// FUNCTION: STARFLEETOP 0x0073e8a3
char* fn_0073e8a3()
{
	int same = 1;
	if (!g_0088f2b0[0].field_4)
		g_0088f2b0[0].field_4 = (char*)malloc(849);
	*g_0088f2b0[0].field_4 = 0;
	fn_0073ea77(g_0088f2b0[0].field_4, 3, g_0088f2b0[1].field_0, "=", g_0088f2b0[1].field_4);
	char* const* last = &g_0088f2b0[1].field_4;
	for (int i = 1; i < 5; )
	{
		strcat(g_0088f2b0[0].field_4, ";");
		++i;
		if (strcmp(*last, g_0088f2b0[i].field_4))
			same = 0;
		last = &g_0088f2b0[i].field_4;
		fn_0073ea77(g_0088f2b0[0].field_4, 3, g_0088f2b0[i].field_0, "=", *last);
	}
	if (!same)
		return g_0088f2b0[0].field_4;
	free(g_0088f2b0[0].field_4);
	g_0088f2b0[0].field_4 = 0;
	return g_0088f2b0[2].field_4;
}

// HYPOTHESIS: the last parameter supplied by both callers is unused.
// A successful expansion caches the spelling and its canonical form.
// FUNCTION: STARFLEETOP 0x0073e95c
char* fn_0073e95c(const char* spec, char* out, unsigned short* ids, unsigned int* page, int)
{
	if (!spec)
		return 0;
	if (spec[0] == 'C' && !spec[1])
	{
		out[0] = 'C';
		out[1] = 0;
		if (ids)
		{
			ids[0] = 0;
			ids[1] = 0;
			ids[2] = 0;
		}
		if (page)
			*page = 0;
		return out;
	}
	if (strcmp(g_0088f228, spec) && strcmp(g_0088f1a4, spec))
	{
		char parts[136];
		if (fn_0073ea9c(parts, spec))
			return 0;
		if (!fn_0074850a(parts, g_00c7ffc8, parts))
			return 0;
		g_00c7ffd0 = g_00c7ffc8[2];
		fn_0073eb68(g_0088f228, parts);
		if (*spec)
			strcpy(g_0088f1a4, spec);
		else
			strcpy(g_0088f1a4, g_0088f228);
	}
	if (ids)
		memcpy(ids, g_00c7ffc8, 6);
	if (page)
		memcpy(page, &g_00c7ffd0, 4);
	strcpy(out, g_0088f228);
	return g_0088f228;
}

#include <stdarg.h>

void fn_007364d0(char* dest, const char* source);

// The initializer of the first locale category in the table at 0x0088f2b0: nothing to do.
// FUNCTION: STARFLEETOP 0x0073ea74
int fn_0073ea74()
{
	return 0;
}

// HYPOTHESIS: 0x0073e8a3 passes the number of source pointers to append.
// FUNCTION: STARFLEETOP 0x0073ea77
void fn_0073ea77(char* dest, int count, ...)
{
	va_list sources;
	va_start(sources, count);
	for (int i = count; i > 0; --i)
		fn_007364d0(dest, va_arg(sources, const char*));
	va_end(sources);
}

// HYPOTHESIS: 0x0073e95c uses a 136-byte result. Language starts at
// +0, country at +64 and the code page at +128.
// FUNCTION: STARFLEETOP 0x0073ea9c
int fn_0073ea9c(char* result, const char* text)
{
	memset(result, 0, 136);
	if (!*text)
		goto finished;
	if (*text == '.' && text[1])
	{
		strcpy(result + 128, text + 1);
finished:
		return 0;
	}
	for (int field = 0; ; ++field)
	{
		int length = strcspn(text, "_.,");
		if (!length)
			return -1;
		const char* next = text + length;
		char sep = *next;
		if (field == 0)
		{
			if (length >= 64 || sep == '.')
				return -1;
			strncpy(result, text, length);
		}
		else if (field == 1)
		{
			if (length >= 64 || sep == '_')
				return -1;
			strncpy(result + 64, text, length);
		}
		else if (field == 2)
		{
			if (sep && sep != ',')
				return -1;
			strncpy(result + 128, text, length);
		}
		else
			return -1;
		if (sep == ',' || !sep)
			return 0;
		text = next + 1;
	}
}

void fn_007364c0(char* dest, const char* source);

// HYPOTHESIS: language, country and code page start at offsets 0, 64 and 128.
// FUNCTION: STARFLEETOP 0x0073eb68
void fn_0073eb68(char* dest, const char* fields)
{
	fn_007364c0(dest, fields);
	if (fields[64])
		fn_0073ea77(dest, 2, "_", fields + 64);
	if (fields[128])
		fn_0073ea77(dest, 2, ".", fields + 128);
}

// HYPOTHESIS: the bound is the field width at 0x0073ebbb.
// FUNCTION: STARFLEETOP 0x0073eddf
unsigned int fn_0073eddf(const char* text, unsigned int limit)
{
	const char* p = text;
	unsigned int left = limit;
	while (left-- && *p)
		++p;
	if (!*p)
		return (unsigned int)(p - text);
	return limit;
}

#include <errno.h>

extern int g_0088ffc8;
double fn_0073f3c0(int kind, int operation, double first, double second, double value, unsigned int control);
unsigned int fn_0073f623(unsigned int control, unsigned int mask);

// HYPOTHESIS: domain error handling for the caller at 0x0073851e.
// FUNCTION: STARFLEETOP 0x0073ee0a
double fn_0073ee0a(int operation, double value, unsigned int control)
{
	if (!g_0088ffc8)
		return fn_0073f3c0(1, operation, value, 0.0, value, control);
	errno = EDOM;
	fn_0073f623(control, 0xffff);
	return value;
}

#include <fpieee.h>

int fn_0073f1a9(int flags, double* result, unsigned int control);
void fn_0073eef6(_FPIEEE_RECORD* record, unsigned int* control, int flags,
	int operation, double* operand, double* result);
int fn_0073f495(int flags);
double fn_0073f3c0(int kind, int operation, double first, double second,
	double result, unsigned int control);
void fn_0073f448(int kind);

// HYPOTHESIS: report one floating-point operand, leaving the second invalid.
// The handler can replace the result and the control word.
// FUNCTION: STARFLEETOP 0x0073ee5e
double fn_0073ee5e(int flags, int operation, double value, double result, unsigned int control)
{
	if (!fn_0073f1a9(flags, &result, control))
	{
		_FPIEEE_RECORD record;
		record.Operand2.OperandValid = 0;
		fn_0073eef6(&record, &control, flags, operation, &value, &result);
	}
	int type = fn_0073f495(flags);
	if (!g_0088ffc8 && type)
		return fn_0073f3c0(type, operation, value, 0.0, result, control);
	fn_0073f448(type);
	fn_0073f623(control, 0xffff);
	return result;
}

int fn_0073f606();
int fn_0073f614();

// HYPOTHESIS: 0x0073ee5e supplies an IEEE exception record. The handler
// can replace the floating-point result and change the caller's control word.
// FUNCTION: STARFLEETOP 0x0073eef6
void fn_0073eef6(_FPIEEE_RECORD* record, unsigned int* control, int flags,
	int operation, double* operand, double* result)
{
	*(unsigned int*)&record->Cause = 0;
	*(unsigned int*)&record->Enable = 0;
	*(unsigned int*)&record->Status = 0;
	unsigned char test = (unsigned char)flags;
	if (test & 16)
	{
		flags = EXCEPTION_FLT_INEXACT_RESULT;
		record->Cause.Inexact = 1;
	}
	if (test & 2)
	{
		flags = EXCEPTION_FLT_UNDERFLOW;
		record->Cause.Underflow = 1;
	}
	if (test & 1)
	{
		flags = EXCEPTION_FLT_OVERFLOW;
		record->Cause.Overflow = 1;
	}
	if (test & 4)
	{
		flags = EXCEPTION_FLT_DIVIDE_BY_ZERO;
		record->Cause.ZeroDivide = 1;
	}
	if (test & 8)
	{
		flags = EXCEPTION_FLT_INVALID_OPERATION;
		record->Cause.InvalidOperation = 1;
	}

	record->Enable.InvalidOperation = !(*control & 0x1);
	record->Enable.ZeroDivide = !(*control & 0x4);
	record->Enable.Overflow = !(*control & 0x8);
	record->Enable.Underflow = !(*control & 0x10);
	record->Enable.Inexact = !(*control & 0x20);
	int status = fn_0073f606();
	if (status & 0x1)
		record->Status.InvalidOperation = 1;
	if (status & 0x4)
		record->Status.ZeroDivide = 1;
	if (status & 0x8)
		record->Status.Overflow = 1;
	if (status & 0x10)
		record->Status.Underflow = 1;
	if (status & 0x20)
		record->Status.Inexact = 1;
	switch (*control & 0xc00)
	{
	case 0: record->RoundingMode = 0; break;
	case 0x800: record->RoundingMode = 2; break;
	case 0x400: record->RoundingMode = 1; break;
	case 0xc00: record->RoundingMode = 3; break;
	}
	switch (*control & 0x300)
	{
	case 0: record->Precision = 2; break;
	case 0x200: record->Precision = 1; break;
	case 0x300: record->Precision = 0; break;
	}
	record->Operation = operation;
	record->Operand1.OperandValid = 1;
	record->Operand1.Format = _FpFormatFp64;
	record->Operand1.Value.Fp64Value = *operand;
	record->Result.OperandValid = 1;
	record->Result.Format = _FpFormatFp64;
	record->Result.Value.Fp64Value = *result;
	fn_0073f614();
	RaiseException(flags, 0, 1, (const DWORD*)&record);

	if (record->Enable.InvalidOperation)
		*control &= ~0x1;
	if (record->Enable.ZeroDivide)
		*control &= ~0x4;
	if (record->Enable.Overflow)
		*control &= ~0x8;
	if (record->Enable.Underflow)
		*control &= ~0x10;
	if (record->Enable.Inexact)
		*control &= ~0x20;
	switch (record->RoundingMode)
	{
	case 0: *control &= ~0xc00; break;
	case 2: *control = (*control & ~0xc00) | 0x800; break;
	case 1: *control = (*control & ~0xc00) | 0x400; break;
	case 3: *control |= 0xc00; break;
	}
	// The original uses the same 0xc00 mask again here.
	switch (record->Precision)
	{
	case 0: *control = (*control & ~0xc00) | 0x300; break;
	case 1: *control = (*control & ~0xc00) | 0x200; break;
	case 2: *control &= ~0xc00; break;
	}
	*result = record->Result.Value.Fp64Value;
}
