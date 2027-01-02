#include <stdarg.h>
#include <math.h>
#include <fpieee.h>
extern int g_0088ffc8;
int fn_0073f1a9(int, double *, unsigned);
int fn_0073f623(int, int);
void fn_0073f448(int);
void fn_0073eef6(_FPIEEE_RECORD *, unsigned *, int, int, double *, double *);

extern char g_0088ede0;
extern int g_0088eddc;
extern unsigned short *g_0088ebd0;
int fn_0073a6d1(int ch, int mask);
void fn_0074a150(const char *digits, unsigned int count, unsigned int *value);
void fn_0074a6ca(unsigned short *value, int power, int extended);

int fn_00747041(unsigned short *value, const char **end, const char *text,
	int extended, int scale, int decimals, int allowSign);

int fn_007475f9(const char *name, int flags, int share, ...);

#include <windows.h>
#include <errno.h>
extern unsigned char *g_00c81a20[];
extern int g_00c81b20;
unsigned long *fn_00737762();
void fn_007376e6(unsigned long error);
long fn_00746c80(int fd);
extern int g_00c802b8;
extern int g_00c7ff78;
int fn_00746a62();
void fn_00746d21(int fd);
int fn_00746b85(int fd, long file);
long fn_0073c826(int fd, long offset, int origin);
int fn_007409cf(int fd, void *buffer, unsigned int count);
int fn_0074a746(int fd, long size);
int fn_0073ca17(int fd);

#include <stdlib.h>
#include <new>
extern int g_00c7ffe8;
extern char **g_00892158;
extern char *g_00892160[];
extern char **g_00c80240;
int fn_00747959(char **names);
void fn_00747ca7(char **names);

int fn_007478c8();

extern unsigned short g_00c8027a, g_00c8027c;
int fn_0074b458(int stringValue, unsigned long locale, unsigned long type, void *out);

// FUNCTION: STARFLEETOP 0x00747512
void fn_00747512(int op, _exception *e, unsigned short *saved)
{
	_FPIEEE_RECORD record;
	unsigned control = *saved;
	int mask;
	switch (e->type) {
	case 1: case 5: mask = 8; break;
	case 2: mask = 4; break;
	case 3: mask = 17; break;
	case 4: mask = 18; break;
	case 7: e->type = 1; goto restore;
	case 8: mask = 16; break;
	default: goto restore;
	}
	if (!fn_0073f1a9(mask, &e->retval, control)) {
		if (op == 16 || op == 22 || op == 29) {
			record.Operand2.Value.Fp64Value = e->arg2;
			record.Operand2.OperandValid = 1;
			record.Operand2.Format = 1;
		} else
			record.Operand2.OperandValid = 0;
		fn_0073eef6(&record, &control, mask, op, &e->arg1, &e->retval);
	}
restore:
	fn_0073f623(control, 0xffff);
	if (e->type == 8 || g_0088ffc8 || !_matherr(e))
		fn_0073f448(e->type);
}

// FUNCTION: STARFLEETOP 0x007475e2
int fn_007475e2(const char *name, int flags, int mode)
{
	return fn_007475f9(name, flags, 0x40, mode);
}

// FUNCTION: STARFLEETOP 0x007475f9
int fn_007475f9(const char *name, int flags, int share, ...)
{
	SECURITY_ATTRIBUTES security;
	security.nLength = sizeof(security);
	security.lpSecurityDescriptor = 0;
	unsigned char state;
	if (flags & 0x80) {
		security.bInheritHandle = 0;
		state = 0x10;
	} else {
		security.bInheritHandle = 1;
		state = 0;
	}
	if (!(flags & 0x8000) && ((flags & 0x4000) || g_00c802b8 != 0x8000))
		state |= 0x80;
	DWORD access, sharing, creation, attributes;
	int fd, result;
	HANDLE file;
	DWORD type;
	switch (flags & 3) {
	case 0: access = GENERIC_READ; break;
	case 1: access = GENERIC_WRITE; break;
	case 2: access = GENERIC_READ | GENERIC_WRITE; break;
	default: goto invalid;
	}
	switch (share) {
	case 0x10: sharing = 0; break;
	case 0x20: sharing = FILE_SHARE_READ; break;
	case 0x30: sharing = FILE_SHARE_WRITE; break;
	case 0x40: sharing = FILE_SHARE_READ | FILE_SHARE_WRITE; break;
	default: goto invalid;
	}
	switch (flags & 0x700) {
	case 0:
	case 0x400: creation = OPEN_EXISTING; break;
	case 0x100: creation = OPEN_ALWAYS; break;
	case 0x200:
	case 0x600: creation = TRUNCATE_EXISTING; break;
	case 0x300: creation = CREATE_ALWAYS; break;
	case 0x500:
	case 0x700: creation = CREATE_NEW; break;
	default:
	invalid:
		errno = EINVAL;
		*fn_00737762() = 0;
		return -1;
	}
	attributes = FILE_ATTRIBUTE_NORMAL;
	if (flags & 0x100) {
		va_list args;
		va_start(args, share);
		int mode = va_arg(args, int);
		va_end(args);
		if (!(mode & ~g_00c7ff78 & 0x80))
			attributes = FILE_ATTRIBUTE_READONLY;
	}
	if (flags & 0x40) {
		attributes |= FILE_FLAG_DELETE_ON_CLOSE;
		access |= DELETE;
	}
	if (flags & 0x1000)
		attributes |= FILE_ATTRIBUTE_TEMPORARY;
	if (flags & 0x20)
		attributes |= FILE_FLAG_SEQUENTIAL_SCAN;
	else if (flags & 0x10)
		attributes |= FILE_FLAG_RANDOM_ACCESS;
	fd = fn_00746a62();
	if (fd == -1) {
		errno = EMFILE;
		*fn_00737762() = 0;
		return -1;
	}
	file = CreateFileA(name, access, sharing, &security, creation, attributes, 0);
	if (file == INVALID_HANDLE_VALUE) {
		fn_007376e6(GetLastError());
		result = -1;
		goto release;
	}
	type = GetFileType(file);
	if (!type) {
		CloseHandle(file);
		fn_007376e6(GetLastError());
		result = -1;
		goto release;
	}
	if (type == FILE_TYPE_CHAR)
		state |= 0x40;
	else if (type == FILE_TYPE_PIPE)
		state |= 8;
	fn_00746b85(fd, (long)file);
	state |= 1;
	g_00c81a20[fd >> 5][36 * (fd & 31) + 4] = state;
	if (!(state & 0x48) && (state & 0x80) && (flags & 2)) {
		char last;
		long end = fn_0073c826(fd, -1, FILE_END);
		if (end == -1) {
			if (*fn_00737762() != ERROR_NEGATIVE_SEEK) {
				fn_0073ca17(fd);
				result = -1;
				goto release;
			}
		} else {
			last = 0;
			if ((!fn_007409cf(fd, &last, 1) && last == 0x1a && fn_0074a746(fd, end) == -1) ||
					fn_0073c826(fd, 0, FILE_BEGIN) == -1) {
				fn_0073ca17(fd);
				result = -1;
				goto release;
			}
		}
	}
	if (!(state & 0x48) && (flags & 8))
		g_00c81a20[fd >> 5][36 * (fd & 31) + 4] |= 0x20;
	result = fd;
release:
	fn_00746d21(fd);
	return result;
}

// FUNCTION: STARFLEETOP 0x007478c8
int fn_007478c8()
{
	int result;
	if (g_00c7ffe8) {
		char **names = (char **)calloc(1, 0xac);
		if (!names) {
			result = 1;
			goto complete;
		}
		if (fn_00747959(names)) {
			fn_00747ca7(names);
			::operator delete(names);
			result = 1;
			goto complete;
		}
		g_00892158 = names;
		fn_00747ca7(g_00c80240);
		::operator delete(g_00c80240);
		g_00c80240 = names;
	} else {
		g_00892158 = g_00892160;
		fn_00747ca7(g_00c80240);
		::operator delete(g_00c80240);
		g_00c80240 = 0;
	}
	result = 0;
complete:
	return result;
}

// FUNCTION: STARFLEETOP 0x00747959
int fn_00747959(char **names)
{
	unsigned long language = g_00c8027a;
	unsigned long country = g_00c8027c;
	if (!names)
		return -1;
	int result = fn_0074b458(1, language, 0x31, &names[1]);
	result |= fn_0074b458(1, language, 0x32, &names[2]);
	result |= fn_0074b458(1, language, 0x33, &names[3]);
	result |= fn_0074b458(1, language, 0x34, &names[4]);
	result |= fn_0074b458(1, language, 0x35, &names[5]);
	result |= fn_0074b458(1, language, 0x36, &names[6]);
	result |= fn_0074b458(1, language, 0x37, &names[0]);
	result |= fn_0074b458(1, language, 0x2a, &names[8]);
	result |= fn_0074b458(1, language, 0x2b, &names[9]);
	result |= fn_0074b458(1, language, 0x2c, &names[10]);
	result |= fn_0074b458(1, language, 0x2d, &names[11]);
	result |= fn_0074b458(1, language, 0x2e, &names[12]);
	result |= fn_0074b458(1, language, 0x2f, &names[13]);
	result |= fn_0074b458(1, language, 0x30, &names[7]);
	result |= fn_0074b458(1, language, 0x44, &names[14]);
	result |= fn_0074b458(1, language, 0x45, &names[15]);
	result |= fn_0074b458(1, language, 0x46, &names[16]);
	result |= fn_0074b458(1, language, 0x47, &names[17]);
	result |= fn_0074b458(1, language, 0x48, &names[18]);
	result |= fn_0074b458(1, language, 0x49, &names[19]);
	result |= fn_0074b458(1, language, 0x4a, &names[20]);
	result |= fn_0074b458(1, language, 0x4b, &names[21]);
	result |= fn_0074b458(1, language, 0x4c, &names[22]);
	result |= fn_0074b458(1, language, 0x4d, &names[23]);
	result |= fn_0074b458(1, language, 0x4e, &names[24]);
	result |= fn_0074b458(1, language, 0x4f, &names[25]);
	result |= fn_0074b458(1, language, 0x38, &names[26]);
	result |= fn_0074b458(1, language, 0x39, &names[27]);
	result |= fn_0074b458(1, language, 0x3a, &names[28]);
	result |= fn_0074b458(1, language, 0x3b, &names[29]);
	result |= fn_0074b458(1, language, 0x3c, &names[30]);
	result |= fn_0074b458(1, language, 0x3d, &names[31]);
	result |= fn_0074b458(1, language, 0x3e, &names[32]);
	result |= fn_0074b458(1, language, 0x3f, &names[33]);
	result |= fn_0074b458(1, language, 0x40, &names[34]);
	result |= fn_0074b458(1, language, 0x41, &names[35]);
	result |= fn_0074b458(1, language, 0x42, &names[36]);
	result |= fn_0074b458(1, language, 0x43, &names[37]);
	result |= fn_0074b458(1, language, 0x28, &names[38]);
	result |= fn_0074b458(1, language, 0x29, &names[39]);
	result |= fn_0074b458(1, country, 0x1f, &names[40]);
	result |= fn_0074b458(1, country, 0x20, &names[41]);
	result |= fn_0074b458(1, country, 0x1003, &names[42]);
	return result;
}

// FUNCTION: STARFLEETOP 0x00747ca7
void fn_00747ca7(char **names)
{
	if (names) {
		::operator delete(names[1]);
		::operator delete(names[2]);
		::operator delete(names[3]);
		::operator delete(names[4]);
		::operator delete(names[5]);
		::operator delete(names[6]);
		::operator delete(names[0]);
		::operator delete(names[8]);
		::operator delete(names[9]);
		::operator delete(names[10]);
		::operator delete(names[11]);
		::operator delete(names[12]);
		::operator delete(names[13]);
		::operator delete(names[7]);
		::operator delete(names[14]);
		::operator delete(names[15]);
		::operator delete(names[16]);
		::operator delete(names[17]);
		::operator delete(names[18]);
		::operator delete(names[19]);
		::operator delete(names[20]);
		::operator delete(names[21]);
		::operator delete(names[22]);
		::operator delete(names[23]);
		::operator delete(names[24]);
		::operator delete(names[25]);
		::operator delete(names[26]);
		::operator delete(names[27]);
		::operator delete(names[28]);
		::operator delete(names[29]);
		::operator delete(names[30]);
		::operator delete(names[31]);
		::operator delete(names[32]);
		::operator delete(names[33]);
		::operator delete(names[34]);
		::operator delete(names[35]);
		::operator delete(names[36]);
		::operator delete(names[37]);
		::operator delete(names[38]);
		::operator delete(names[39]);
		::operator delete(names[40]);
		::operator delete(names[41]);
		::operator delete(names[42]);
	}
}
