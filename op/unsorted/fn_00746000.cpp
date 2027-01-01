// Unit:      unsorted/fn_00746000.cpp
// Functions: 0x00746075 to 0x00746fd8, 43 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <stdlib.h>
#include <fpieee.h>

// HYPOTHESIS: each descriptor spans 36 bytes including its critical section.
// The table holds at most 64 groups of 32, allocated as the group is needed.
struct fn_00746a62_file {
	long handle;
	unsigned char flags, lookahead;
	int initialized;
	CRITICAL_SECTION lock;
};
typedef char check_descriptor_size[sizeof(fn_00746a62_file) == 36 ? 1 : -1];
extern unsigned char *g_00c81a20[64];

static inline fn_00746a62_file *descriptorGroup(int group)
{
	return reinterpret_cast<fn_00746a62_file *>(g_00c81a20[group]);
}

extern int g_00c81b20;
extern int g_0088ebc4;
extern unsigned short *g_0088ebd0;
extern int g_00c7ffdc, g_00c7ffec, g_0088eddc;
extern LONG g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_007376e6(unsigned long);
#include <errno.h>
#include <string.h>
unsigned long *fn_00737762();
void fn_00746cc2(int fd);
void fn_00746d21(int fd);
long fn_00746c80(int fd);
__int64 fn_00746db4(int fd, __int64 distance, int origin);
int fn_00746e96(wchar_t *dest, const char *src, unsigned int count);

#include <string.h>
extern "C" void __cdecl _amsg_exit(int);
extern int g_0088f71c;
int fn_0074a076(unsigned int a, unsigned int b, unsigned int *out);
int fn_00747041(unsigned short *value, const char **end, const char *text,
	int extended, int scale, int decimals, int allowSign);
void fn_00746596(unsigned int *dest, const unsigned int *src);
void fn_007465b1(unsigned int *value);
int fn_007465bd(const unsigned int *value);

// HYPOTHESIS: the two conversion tables describe the target exponent range,
// significant bits, exponent width, total width and bias of double and float.
struct fn_00746665_format {
	int maximum, minimum, precision, exponentBits, width, bias;
};

extern fn_00746665_format g_0088f820, g_0088f838;
int fn_00746fd8(char *dest, wchar_t c);

// HYPOTHESIS: the copy at 0x007468ce carries a VC6 extended value,
// occupying ten bytes in three stack slots. The sign and exponent are W[4].
typedef char check_fp80_size[sizeof(_FP80) == 10 ? 1 : -1];

int fn_0074a217(_FP80 value, int precision, int flags, char *out);
void fn_0074692a(_FP80 *out, const double *number);
// HYPOTHESIS: thread data at +0x50 points to a ten-entry exception table.
// Signal 8 is dispatched with an additional exception code.
typedef void (__cdecl *fn_00746146_handler)(int);
typedef void (__cdecl *fn_00746146_fp)(int, int);
struct fn_007462c8_entry {
	unsigned exception;
	int key;
	fn_00746146_handler handler;
};
extern fn_00746146_handler g_00c80228, g_00c8022c, g_00c80230, g_00c80234;
extern int g_0088f710, g_0088f714;
// HYPOTHESIS: fields 20 through 22 are the per-thread exception table,
// exception context and floating point code.
struct fn_00746146_thread {
	int reserved[20];
	fn_007462c8_entry *table;
	int context, fp;
};
int *fn_0073c023();
fn_007462c8_entry *fn_007462c8(int key, fn_007462c8_entry *table);
void fn_0073b130(int);
void fn_0073b191(int);
extern "C" __declspec(noreturn) void __cdecl _exit(int);


#include <string.h>

int fn_0074646b(const unsigned int *value, int bit);
int fn_007464b4(unsigned int *value, int bit);


unsigned int fn_00746350(unsigned short control);
unsigned int fn_007463e2(unsigned int flags);

// FUNCTION: STARFLEETOP 0x00746146
int fn_00746146(int sig)
{
	int locked = 0;
	fn_00746146_thread *thread;
	int savedException, savedCode;
	fn_00746146_handler handler, *slot;
	switch (sig) {
	case 2:
		slot = &g_00c80228;
		handler = *slot;
		locked = 1;
		break;
	case 4:
	case 8:
	case 11:
		thread = (fn_00746146_thread *)fn_0073c023();
		slot = &fn_007462c8(sig, thread->table)->handler;
		handler = *slot;
		break;
	case 15:
		slot = &g_00c80234;
		handler = *slot;
		locked = 1;
		break;
	case 21:
		slot = &g_00c8022c;
		handler = *slot;
		locked = 1;
		break;
	case 22:
		slot = &g_00c80230;
		handler = *slot;
		locked = 1;
		break;
	default:
		return -1;
	}
	if (locked)
		fn_0073b130(1);
	if (handler == (fn_00746146_handler)1) {
		if (locked)
			fn_0073b191(1);
		return 0;
	}
	else if (!handler) {
		if (locked)
			fn_0073b191(1);
		_exit(3);
	}
	if (sig == 8 || sig == 11 || sig == 4) {
		savedException = thread->context;
		thread->context = 0;
		if (sig == 8) {
			savedCode = thread->fp;
			thread->fp = 140;
		}
	}
	if (sig == 8) {
		for (int i = g_0088f710; i < g_0088f710 + g_0088f714; ++i)
			thread->table[i].handler = 0;
	} else
		*slot = 0;
	if (locked)
		fn_0073b191(1);
	if (sig == 8)
		((fn_00746146_fp)handler)(8, thread->fp);
	else
		handler(sig);
	if (sig == 8 || sig == 11 || sig == 4) {
		thread->context = savedException;
		if (sig == 8)
			thread->fp = savedCode;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x007462c8
fn_007462c8_entry *fn_007462c8(int key, fn_007462c8_entry *table)
{
	fn_007462c8_entry *entry = table;
	while (entry->key != key) {
		if (++entry >= table + g_0088f71c)
			break;
	}
	if (entry >= table + g_0088f71c || entry->key != key)
		return 0;
	return entry;
}

unsigned int fn_00746305(unsigned int value, unsigned int mask);

// FUNCTION: STARFLEETOP 0x0074633a
unsigned int fn_0074633a(unsigned int value, unsigned int mask)
{
	return fn_00746305(value, mask & ~0x80000U);
}

// FUNCTION: STARFLEETOP 0x00746350
unsigned int fn_00746350(unsigned short control)
{
	unsigned int flags = 0;
	if (control & 0x1)
		flags |= 0x10;
	if (control & 0x4)
		flags |= 0x8;
	if (control & 0x8)
		flags |= 0x4;
	if (control & 0x10)
		flags |= 0x2;
	if (control & 0x20)
		flags |= 0x1;
	if (control & 0x2)
		flags |= 0x80000;
	switch (control & 0xc00) {
	case 0:
		flags |= 0;
		break;
	case 0x400:
		flags |= 0x100;
		break;
	case 0x800:
		flags |= 0x200;
		break;
	case 0xc00:
		flags |= 0x300;
		break;
	}
	switch (control & 0x300) {
	case 0x0:
		flags |= 0x20000;
		break;
	case 0x300:
		flags |= 0;
		break;
	case 0x200:
		flags |= 0x10000;
		break;
	}
	if (control & 0x1000)
		flags |= 0x40000;
	return flags;
}

// FUNCTION: STARFLEETOP 0x007463e2
unsigned int fn_007463e2(unsigned int flags)
{
	unsigned int control = 0;
	if (flags & 0x10)
		control |= 0x1;
	if (flags & 0x8)
		control |= 0x4;
	if (flags & 0x4)
		control |= 0x8;
	if (flags & 0x2)
		control |= 0x10;
	if (flags & 0x1)
		control |= 0x20;
	if (flags & 0x80000)
		control |= 0x2;
	switch (flags & 0x300) {
	case 0:
		control |= 0;
		break;
	case 0x100:
		control |= 0x400;
		break;
	case 0x200:
		control |= 0x800;
		break;
	case 0x300:
		control |= 0xc00;
		break;
	}
	switch (flags & 0x30000) {
	case 0x0:
		control |= 0x300;
		break;
	case 0x10000:
		control |= 0x200;
		break;
	}
	if (flags & 0x40000)
		control |= 0x1000;
	return control;
}

// FUNCTION: STARFLEETOP 0x0074646b
int fn_0074646b(const unsigned int *value, int bit)
{
	int index = bit / 32;
	int shift = 31 - bit % 32;
	if (value[index] & ~(~0U << shift))
		return 0;
	while (++index < 3)
		if (value[index])
			return 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x007464b4
int fn_007464b4(unsigned int *value, int bit)
{
	int index = bit / 32;
	int shift = 31 - bit % 32;
	int carry = fn_0074a076(value[index], 1U << shift, &value[index]);
	while (--index >= 0 && carry)
		carry = fn_0074a076(value[index], 1, &value[index]);
	return carry;
}

// FUNCTION: STARFLEETOP 0x0074650a
int fn_0074650a(unsigned int *value, int precision)
{
	int last = precision - 1;
	int next = last + 1;
	int carry = 0;
	int index = next / 32;
	int shift = 31 - next % 32;
	unsigned int *word = &value[index];
	if ((*word & (1U << shift)) != 0 && fn_0074646b(value, next + 1) == 0)
		carry = fn_007464b4(value, last);
	*word &= ~0U << shift;
	for (int k = index + 1; k < 3; ++k)
		value[k] = 0;
	return carry;
}

// FUNCTION: STARFLEETOP 0x00746596
void fn_00746596(unsigned *destination, const unsigned *source)
{
	const unsigned *src = source;
	unsigned *dest = destination;
	for (int i = 0; i < 3; ++i)
		*dest++ = *src++;
}

// FUNCTION: STARFLEETOP 0x007465b1
void fn_007465b1(unsigned int *value)
{
	for (int i = 0; i < 3; ++i)
		*value++ = 0;
}

// FUNCTION: STARFLEETOP 0x007465bd
int fn_007465bd(const unsigned int *value)
{
	for (int i = 0; i < 3; ++i) {
		if (value[i])
			return 0;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x007465d8
void fn_007465d8(unsigned int *value, int count)
{
	unsigned int *p = value;
	int words = count / 32;
	int shift = count % 32;
	unsigned mask = ~(~0u << shift);
	unsigned carry = 0;
	int i;
	for (i = 0; i < 3; ++i) {
		// MATCH-ONLY: VC6 keeps the low bits in a stack slot while shifting.
		// Without the temporary spill it chooses different registers throughout.
		volatile unsigned rest = *p & mask;
		*p = (*p >> shift) | carry;
		carry = (unsigned)((unsigned __int64)rest << (32 - shift));
		++p;
	}
	for (i = 2; i >= 0; --i) {
		if (i >= words)
			value[i] = value[i - words];
		else
			value[i] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00746665
int fn_00746665(unsigned short *value, void *out, const fn_00746665_format *format)
{
	int exponent = (value[5] & 0x7fff) - 0x3fff;
	int sign = value[5] & 0x8000;
	unsigned int mantissa[3], saved[3];
	mantissa[0] = *(unsigned int *)(value + 3);
	mantissa[1] = *(unsigned int *)(value + 1);
	mantissa[2] = (unsigned int)value[0] << 16;
	int result, biased;
	if (exponent == -0x3fff) {
		biased = 0;
		if (fn_007465bd(mantissa))
			result = 0;
		else {
			fn_007465b1(mantissa);
			result = 2;
		}
	} else {
		fn_00746596(saved, mantissa);
		if (fn_0074650a(mantissa, format->precision))
			++exponent;
		if (exponent < format->minimum - format->precision) {
			fn_007465b1(mantissa);
			biased = 0;
			result = 2;
		} else if (exponent <= format->minimum) {
			int shift = format->minimum - exponent;
			fn_00746596(mantissa, saved);
			fn_007465d8(mantissa, shift);
			fn_0074650a(mantissa, format->precision);
			fn_007465d8(mantissa, format->exponentBits + 1);
			biased = 0;
			result = 2;
		} else if (exponent >= format->maximum) {
			fn_007465b1(mantissa);
			mantissa[0] |= 0x80000000U;
			fn_007465d8(mantissa, format->exponentBits);
			biased = format->maximum + format->bias;
			result = 1;
		} else {
			biased = exponent + format->bias;
			mantissa[0] &= 0x7fffffff;
			fn_007465d8(mantissa, format->exponentBits);
			result = 0;
		}
	}
	unsigned int high = ((unsigned int)biased << (31 - format->exponentBits))
		| (sign ? 0x80000000U : 0) | mantissa[0];
	if (format->width == 64) {
		((unsigned int *)out)[1] = high;
		((unsigned int *)out)[0] = mantissa[1];
	} else if (format->width == 32)
		*(unsigned int *)out = high;
	return result;
}

// FUNCTION: STARFLEETOP 0x007467d1
int fn_007467d1(unsigned short *value, double *result)
{
	return fn_00746665(value, result, &g_0088f820);
}

// FUNCTION: STARFLEETOP 0x007467e7
int fn_007467e7(unsigned short *value, float *result)
{
	return fn_00746665(value, result, &g_0088f838);
}

// FUNCTION: STARFLEETOP 0x007467fd
int fn_007467fd(double *result, const char *text)
{
	unsigned short value[6];
	fn_00747041(value, &text, text, 0, 0, 0, 0);
	return fn_007467d1(value, result);
}

// FUNCTION: STARFLEETOP 0x0074682a
int fn_0074682a(float *result, const char *text)
{
	unsigned short value[6];
	fn_00747041(value, &text, text, 0, 0, 0, 0);
	return fn_007467e7(value, result);
}

// FUNCTION: STARFLEETOP 0x00746857
void fn_00746857(char *out, int count, int *parts)
{
	const char *digits = (const char *)parts[3];
	char *p = out + 1;
	*out = '0';
	for (; count > 0; --count)
		*p++ = (char)(*digits ? *digits++ : 0x30);
	*p = 0;
	if (count >= 0 && *digits >= '5') {
		while (*--p == '9')
			*p = '0';
		++*p;
	}
	if (*out == '1')
		++parts[1];
	else
		memmove(out, out + 1, strlen(out + 1) + 1);
}

// FUNCTION: STARFLEETOP 0x007468ce
int *fn_007468ce(double value, int *parts, char *digits)
{
	_FP80 extended;
	char converted[28];
	fn_0074692a(&extended, &value);
	parts[2] = fn_0074a217(extended, 17, 0, converted);
	parts[0] = converted[2];
	parts[1] = *(short *)converted;
	strcpy(digits, converted + 4);
	parts[3] = (int)digits;
	return parts;
}

// FUNCTION: STARFLEETOP 0x0074692a
void fn_0074692a(_FP80 *out, const double *number)
{
	unsigned int *mantissa = (unsigned int *)out->W;
	unsigned int integer = 0x80000000U;
	unsigned short upper = ((const unsigned short *)number)[3];
	unsigned short exponent = (upper >> 4) & 0x7ff;
	unsigned int sign = upper & 0x8000;
	unsigned int high = ((const unsigned int *)number)[1] & 0xfffff;
	unsigned int low = *(const unsigned int *)number;
	unsigned short power;
	switch (exponent) {
	case 0x7ff:
		power = 0x7fff;
		break;
	default:
		power = exponent + 0x3c00;
		break;
	case 0:
		if (!high && !low) {
			mantissa[0] = mantissa[1] = 0;
			out->W[4] = 0;
			return;
		}
		power = exponent + 0x3c01;
		integer = 0;
	}
	mantissa[1] = (low >> 21) | (high << 11) | integer;
	mantissa[0] = low << 11;
	while (!(mantissa[1] & 0x80000000U)) {
		mantissa[1] = (mantissa[0] >> 31) | (mantissa[1] << 1);
		mantissa[0] <<= 1;
		--power;
	}
	out->W[4] = (unsigned short)(sign | power);
}

// FUNCTION: STARFLEETOP 0x007469e0
void fn_007469e0()
{
	_amsg_exit(2);
}

// FUNCTION: STARFLEETOP 0x007469e9
int fn_007469e9(const void *p, unsigned int size)
{
	int valid = 1;
	if (IsBadReadPtr(p, size))
		valid = 0;
	return valid;
}

// FUNCTION: STARFLEETOP 0x00746a05
int fn_00746a05(void *p, unsigned int size)
{
	int valid = 1;
	if (IsBadWritePtr(p, size))
		valid = 0;
	return valid;
}

// FUNCTION: STARFLEETOP 0x00746a21
int fn_00746a21(FARPROC p)
{
	int valid = 1;
	if (IsBadCodePtr(p))
		valid = 0;
	return valid;
}

// FUNCTION: STARFLEETOP 0x00746a39
int fn_00746a39(int fd)
{
	if ((unsigned)fd >= (unsigned)g_00c81b20)
		return 0;
	return descriptorGroup(fd >> 5)[fd & 31].flags & 0x40;
}

// FUNCTION: STARFLEETOP 0x00746a62
int fn_00746a62()
{
	int fd = -1;
	fn_0073b130(18);
	for (int group = 0; group < 64; ++group) {
		fn_00746a62_file *file = descriptorGroup(group);
		if (file) {
			for (; file < descriptorGroup(group) + 32; ++file) {
				if (file->flags & 1)
					continue;
				if (!file->initialized) {
					fn_0073b130(17);
					if (!file->initialized) {
						InitializeCriticalSection(&file->lock);
						++file->initialized;
					}
					fn_0073b191(17);
				}
				EnterCriticalSection(&file->lock);
				if (!(file->flags & 1)) {
					file->handle = -1;
					fd = group * 32 + (file - descriptorGroup(group));
					break;
				}
				LeaveCriticalSection(&file->lock);
			}
			if (fd != -1)
				break;
		} else {
			file = (fn_00746a62_file *)malloc(32 * sizeof(*file));
			if (!file)
				break;
			g_00c81b20 += 32;
			g_00c81a20[group] = reinterpret_cast<unsigned char *>(file);
			for (; file < descriptorGroup(group) + 32; ++file) {
				file->flags = 0;
				file->handle = -1;
				file->initialized = 0;
				file->lookahead = '\n';
			}
			fd = group * 32;
			fn_00746cc2(fd);
			break;
		}
	}
	fn_0073b191(18);
	return fd;
}

// FUNCTION: STARFLEETOP 0x00746b85
int fn_00746b85(int fd, long handle)
{
	if ((unsigned)fd < (unsigned)g_00c81b20 && descriptorGroup(fd >> 5)[fd & 31].handle == -1) {
		if (g_0088ebc4 == 1) {
			switch (fd) {
			case 0:
				SetStdHandle(STD_INPUT_HANDLE, (HANDLE)handle);
				break;
			case 1:
				SetStdHandle(STD_OUTPUT_HANDLE, (HANDLE)handle);
				break;
			case 2:
				SetStdHandle(STD_ERROR_HANDLE, (HANDLE)handle);
				break;
			}
		}
		descriptorGroup(fd >> 5)[fd & 31].handle = handle;
		return 0;
	}
	errno = 9;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x00746c01
int fn_00746c01(int fd)
{
	if ((unsigned)fd < (unsigned)g_00c81b20 && (descriptorGroup(fd >> 5)[fd & 31].flags & 1) &&
	    descriptorGroup(fd >> 5)[fd & 31].handle != -1) {
		if (g_0088ebc4 == 1) {
			switch (fd) {
			case 0:
				SetStdHandle(STD_INPUT_HANDLE, 0);
				break;
			case 1:
				SetStdHandle(STD_OUTPUT_HANDLE, 0);
				break;
			case 2:
				SetStdHandle(STD_ERROR_HANDLE, 0);
				break;
			}
		}
		descriptorGroup(fd >> 5)[fd & 31].handle = -1;
		return 0;
	}
	errno = 9;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x00746c80
long fn_00746c80(int fd)
{
	if ((unsigned)fd < (unsigned)g_00c81b20) {
		fn_00746a62_file *file = &descriptorGroup(fd >> 5)[fd & 31];
		if (file->flags & 1)
			return file->handle;
	}
	errno = 9;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x00746cc2
void fn_00746cc2(int fd)
{
	fn_00746a62_file *file = &descriptorGroup(fd >> 5)[fd & 31];
	int *initialized = &file->initialized;
	if (!*initialized) {
		fn_0073b130(17);
		if (!*initialized) {
			InitializeCriticalSection(&file->lock);
			++*initialized;
		}
		fn_0073b191(17);
	}
	EnterCriticalSection(&descriptorGroup(fd >> 5)[fd & 31].lock);
}

// FUNCTION: STARFLEETOP 0x00746d21
void fn_00746d21(int fd)
{
	LeaveCriticalSection(&descriptorGroup(fd >> 5)[fd & 31].lock);
}

// FUNCTION: STARFLEETOP 0x00746d43
__int64 fn_00746d43(int fd, __int64 distance, int origin)
{
	if ((unsigned)fd < (unsigned)g_00c81b20 && (descriptorGroup(fd >> 5)[fd & 31].flags & 1)) {
		fn_00746cc2(fd);
		__int64 result = fn_00746db4(fd, distance, origin);
		fn_00746d21(fd);
		return result;
	}
	errno = 9;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x00746db4
__int64 fn_00746db4(int fd, __int64 distance, int origin)
{
	LARGE_INTEGER offset;
	offset.QuadPart = distance;
	HANDLE handle = (HANDLE)fn_00746c80(fd);
	if (handle == INVALID_HANDLE_VALUE) {
		errno = 9;
		return -1;
	}
	offset.LowPart = SetFilePointer(handle, offset.LowPart, &offset.HighPart, origin);
	DWORD error;
	if (offset.LowPart == 0xffffffff && (error = GetLastError()) != 0) {
		fn_007376e6(error);
		return -1;
	}
	descriptorGroup(fd >> 5)[fd & 31].flags &= ~2;
	return offset.QuadPart;
}

// FUNCTION: STARFLEETOP 0x00746e39
int fn_00746e39(wchar_t *dest, const char *src, unsigned int count)
{
	int locked;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48) {
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	} else
		locked = 0;
	int result = fn_00746e96(dest, src, count);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return result;
}

// FUNCTION: STARFLEETOP 0x00746e96
int fn_00746e96(wchar_t *dest, const char *src, unsigned int count)
{
	if (!src || !count)
		return 0;
	if (!*src) {
		if (dest)
			*dest = 0;
		return 0;
	}
	if (!g_00c7ffdc) {
		if (dest)
			*dest = (unsigned char)*src;
		return 1;
	}
	if (g_0088ebd0[(unsigned char)*src] & 0x8000) {
		if (g_0088eddc <= 1 || (int)count < g_0088eddc ||
		    !MultiByteToWideChar(g_00c7ffec, 9, src, g_0088eddc, dest, dest != 0)) {
			if (count < (unsigned)g_0088eddc || !src[1]) {
				errno = 42;
				return -1;
			}
		}
		return g_0088eddc;
	}
	else if (!MultiByteToWideChar(g_00c7ffec, 9, src, 1, dest, dest != 0)) {
		errno = 42;
		return -1;
	} else
		return 1;
}

// FUNCTION: STARFLEETOP 0x00746f7f
int fn_00746f7f(char *dest, wchar_t c)
{
	int locked;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48) {
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	} else
		locked = 0;
	int result = fn_00746fd8(dest, c);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return result;
}

// FUNCTION: STARFLEETOP 0x00746fd8
int fn_00746fd8(char *dest, wchar_t c)
{
	if (!dest)
		return 0;
	if (!g_00c7ffdc) {
		if (c <= 255) {
			*dest = (char)c;
			return 1;
		}
	} else {
		BOOL usedDefault = FALSE;
		int count = WideCharToMultiByte(g_00c7ffec, 0x220, &c, 1, dest, g_0088eddc, 0, &usedDefault);
		if (count && !usedDefault)
			return count;
	}
	errno = 42;
	return -1;
}
