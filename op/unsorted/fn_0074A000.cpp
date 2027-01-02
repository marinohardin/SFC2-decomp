void fn_0074a123(unsigned int *value);

#include <string.h>
void fn_0074a0f5(unsigned int *value);
void fn_0074a097(unsigned int *value, const unsigned int *addend);

void fn_0074a150(const char *digits, unsigned int count, unsigned int *value);

#include <fpieee.h>

// HYPOTHESIS: five 16-bit words occupy three stack slots.
// The fifth word carries the sign and exponent.
typedef char check_fp80_size[sizeof(_FP80) == 10 ? 1 : -1];

#include <string.h>
void fn_0074a6ca(unsigned short *value, int power, int extended);
void fn_0074a4aa(unsigned short *value, const unsigned short *factor);

int fn_0074a217(_FP80 value, int precision, int flags, char *out);

int fn_0074a076(unsigned int a, unsigned int b, unsigned int *out);

extern const unsigned short g_00892210[];
extern const unsigned short g_00892370[];

#include <windows.h>
#include <errno.h>
unsigned long *fn_00737762();
long fn_00746c80(int fd);
long fn_0073c826(int fd, long offset, int origin);
int fn_0073c35e(int fd, const void *buffer, unsigned int count);
int fn_0074b63d(int fd, int mode);

int fn_0074a746(int fd, long size);

#include <stdlib.h>
extern char **g_00892158;

extern "C" char *__cdecl _Getdays(void);

extern "C" char *__cdecl _Getmonths(void);

#include <time.h>
extern LONG g_00c81d4c;
extern int g_00c81d48;
extern int g_00c819f8;
extern unsigned short *g_0088ebd0;
void fn_0073b130(int index);
void fn_0073b191(int index);
struct fn_0074b189_Strings;
void fn_0074acbb(char code, const struct tm *time, char **dest, unsigned int *remaining, fn_0074b189_Strings *names);

unsigned int fn_0074abc1(char *dest, unsigned int size, const char *format, const struct tm *time, void *names);

extern int g_00c819f8, g_00c819fc;
extern char *g_0088f670[];
void fn_00740d64();
void fn_0074b0aa(const char *text, char **dest, unsigned int *remaining);
void fn_0074b0d1(int number, unsigned int width, char **dest, unsigned int *remaining);
void fn_0074b189(const char *format, const struct tm *time, char **dest, unsigned int *remaining, fn_0074b189_Strings *names);

// FUNCTION: STARFLEETOP 0x0074a076
int fn_0074a076(unsigned int a, unsigned int b, unsigned int *out)
{
	unsigned int sum = a + b;
	int overflow = 0;
	if (sum < a || sum < b)
		overflow = 1;
	*out = sum;
	return overflow;
}

// FUNCTION: STARFLEETOP 0x0074a0f5
void fn_0074a0f5(unsigned int *value)
{
	unsigned int low = value[0] >> 31;
	unsigned int middle = value[1] >> 31;
	value[0] <<= 1;
	value[1] = (value[1] << 1) | low;
	value[2] = (value[2] << 1) | middle;
}

// FUNCTION: STARFLEETOP 0x0074a123
void fn_0074a123(unsigned int *value)
{
	unsigned carry2 = (value[2] & 1) << 31;
	unsigned carry1 = (value[1] & 1) << 31;
	value[2] >>= 1;
	value[1] = (value[1] >> 1) | carry2;
	value[0] = (value[0] >> 1) | carry1;
}

// FUNCTION: STARFLEETOP 0x0074a150
void fn_0074a150(const char *digits, unsigned int count, unsigned int *value)
{
	unsigned int exponent = 0x404e;
	value[0] = 0;
	value[1] = 0;
	value[2] = 0;
	for (; count > 0; --count, ++digits) {
		struct Mantissa { unsigned int limb[3]; };
		Mantissa temp = *(const Mantissa *)value;
		fn_0074a0f5(value);
		fn_0074a0f5(value);
		fn_0074a097(value, temp.limb);
		fn_0074a0f5(value);
		temp.limb[1] = 0;
		temp.limb[2] = 0;
		temp.limb[0] = *digits;
		fn_0074a097(value, temp.limb);
	}
	while (!value[2]) {
		value[2] = value[1] >> 16;
		value[1] = (value[0] >> 16) | (value[1] << 16);
		value[0] <<= 16;
		exponent += (unsigned short)-16;
	}
	while (!(value[2] & 0x8000)) {
		fn_0074a0f5(value);
		exponent += (unsigned short)-1;
	}
	((unsigned short *)value)[5] = exponent;
}

// FUNCTION: STARFLEETOP 0x0074a217
int fn_0074a217(_FP80 value, int precision, int flags, char *out)
{
	unsigned char tenth[12] = {0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xcc, 0xfb, 0x3f};
	int status = 1;
	const unsigned int *mantissa = (const unsigned int *)value.W;
	unsigned short negative = value.W[4] & 0x8000;
	unsigned short power = value.W[4] & 0x7fff;
	if (negative)
		out[2] = '-';
	else
		out[2] = ' ';
	// MATCH-ONLY: in 0x0074a217 the mask leaves a nonnegative short. A switch retains the shared exponent check.
	switch ((short)power) {
	case 0:
		if (!mantissa[1] && !mantissa[0]) {
			*(short *)out = 0;
			out[2] = ' ';
			out[3] = 1;
			out[4] = '0';
			out[5] = 0;
			return 1;
		}
		break;
	}
	if (power == 0x7fff) {
		*(short *)out = 1;
		if ((mantissa[1] != 0x80000000 || mantissa[0]) && !(mantissa[1] & 0x40000000)) {
			strcpy(out + 4, "1#SNAN");
			out[3] = 6;
		} else if (negative && mantissa[1] == 0xc0000000 && !mantissa[0]) {
			strcpy(out + 4, "1#IND");
			goto shortText;
		} else if (mantissa[1] == 0x80000000 && !mantissa[0]) {
			strcpy(out + 4, "1#INF");
			shortText:
			out[3] = 5;
			status = 0;
			goto done;
		} else {
			strcpy(out + 4, "1#QNAN");
			out[3] = 6;
		}
		status = 0;
		goto done;
	}
	{
		int decimal = (power * 0x4d10 + ((power >> 8) + 2 * (mantissa[1] >> 24)) * 77 -
				0x134312f4);
		decimal >>= 16;
		unsigned short number[6];
		number[0] = 0;
		number[5] = power;
		*(unsigned int *)(number + 1) = mantissa[0];
		*(unsigned int *)(number + 3) = mantissa[1];
		fn_0074a6ca(number, -(short)decimal, 1);
		if (number[5] >= 0x3fff) {
			++decimal;
			fn_0074a4aa(number, (const unsigned short *)tenth);
		}
		*(short *)out = (short)decimal;
		if (flags & 1) {
			precision += (short)decimal;
			if (precision <= 0) {
				*(short *)out = 0;
				out[2] = ' ';
				out[3] = 1;
				out[4] = '0';
				out[5] = 0;
				return 1;
			}
		}
		if (precision > 21)
			precision = 21;
		int shift = number[5] - 0x3ffe;
		number[5] = 0;
		int i;
		for (i = 0; i < 8; i++)
			fn_0074a0f5((unsigned int *)number);
		if (shift < 0) {
			for (i = (-shift & 0xff); i > 0; --i)
				fn_0074a123((unsigned int *)number);
		}
		char *p = out + 4;
		for (i = 0; i < precision + 1; i++) {
			struct M { unsigned int word[3]; } temp;
			temp = *(M *)number;
			fn_0074a0f5((unsigned int *)number);
			fn_0074a0f5((unsigned int *)number);
			fn_0074a097((unsigned int *)number, temp.word);
			fn_0074a0f5((unsigned int *)number);
			*p++ = ((unsigned char *)number)[11] + '0';
			((unsigned char *)number)[11] = 0;
		}
		char round = *--p;
		--p;
		if (round >= '5') {
			while (p >= out + 4 && *p == '9')
				*p-- = '0';
			if (p < out + 4) {
				++p;
				++*(short *)out;
			}
			++*p;
		} else {
			while (p >= out + 4 && *p == '0')
				--p;
			if (p < out + 4) {
				*(short *)out = 0;
				out[2] = ' ';
				out[3] = 1;
				out[4] = '0';
				out[5] = 0;
				return 1;
			}
		}
		out[3] = (char)(p - out - 3);
	}
	out[4 + out[3]] = 0;
done:
	return status;
}

// FUNCTION: STARFLEETOP 0x0074a4aa
void fn_0074a4aa(unsigned short *value, const unsigned short *factor)
{
	int lost = 0;
	unsigned int product[3];
	product[2] = product[1] = product[0] = 0;
	unsigned short *parts = (unsigned short *)product;
	unsigned short sign = (value[5] ^ factor[5]) & 0x8000;
	unsigned short left = value[5] & 0x7fff;
	unsigned short right = factor[5] & 0x7fff;
	unsigned short power = left + right;

	int i;
	// MATCH-ONLY: in 0x0074a4aa, keep the row index distinct from the count and the element cursors.
	const volatile int &rowIndex = i;
	// HYPOTHESIS: the carry follows the two-word sum in a 12-byte accumulator.
	size_t carryAddress;
	if (left >= 0x7fff || right >= 0x7fff || power > 0xbffd)
		goto overflow;
	if (power <= 0x3fbf) {
		((unsigned int *)value)[0] = ((unsigned int *)value)[1] = ((unsigned int *)value)[2] = 0;
		return;
	}
	if (!left) {
		++power;
		if (!(((unsigned int *)value)[2] & 0x7fffffff) && !((unsigned int *)value)[1] && !((unsigned int *)value)[0]) {
			value[5] = 0;
			return;
		}
	}
	if (!right) {
		++power;
		if (!(((const unsigned int *)factor)[2] & 0x7fffffff) && !((const unsigned int *)factor)[1] && !((const unsigned int *)factor)[0])
			goto zero;
	}

	int count;
	i = 0;
	carryAddress = (size_t)(parts + 2);
	count = 5;
	do {
		int pos = rowIndex;
		pos += pos;
		for (int j = 0, r = 0; j < count; ++j, --r) {
			unsigned int term = (unsigned int)*(unsigned short *)((unsigned char *)value + pos + 2 * j)
				* factor[4 + r];
			unsigned int *sum = (unsigned int *)(carryAddress - 4);
			if (fn_0074a076(*sum, term, sum))
				++*(unsigned short *)carryAddress;
		}
		carryAddress += 2;
		++i;
	} while (--count > 0);
	power -= 0x3ffe;
	while ((short)power > 0 && !(((unsigned char *)product)[11] & 0x80)) {
		fn_0074a0f5(product);
		--power;
	}
	if ((short)power <= 0) {
		--power;
		while ((short)power < 0) {
			if (*(unsigned char *)product & 1)
				++lost;
			fn_0074a123(product);
			++power;
		}
		if (lost)
			*(unsigned char *)product |= 1;
	}
	if (parts[0] > 0x8000 || (product[0] & 0x1ffff) == 0x18000) {
		unsigned int *lo = (unsigned int *)(parts + 1);
		unsigned int *hi = (unsigned int *)(parts + 3);
		if (*lo == 0xffffffff) {
			*lo = 0;
			if (*hi == 0xffffffff) {
				*hi = 0;
				if (parts[5] == 0xffff) {
					++power;
					parts[5] = 0x8000;
				} else
					++parts[5];
			} else
				++*hi;
		} else
			++*lo;
	}
	if (power >= 0x7fff)
		goto overflow;
	value[0] = parts[1];
	*(unsigned int *)(value + 1) = product[1];
	*(unsigned int *)(value + 3) = product[2];
	value[5] = sign | power;
	return;
zero:
	((unsigned int *)value)[0] = ((unsigned int *)value)[1] = ((unsigned int *)value)[2] = 0;
	return;
overflow:
	((unsigned int *)value)[2] = sign ? 0xffff8000 : 0x7fff8000;
	((unsigned int *)value)[0] = ((unsigned int *)value)[1] = 0;
}

// FUNCTION: STARFLEETOP 0x0074a6ca
void fn_0074a6ca(unsigned short *value, int power, int extended)
{
	unsigned long table = (unsigned long)g_00892210 - 8 * 12;
	if (!power)
		return;
	if (power < 0) {
		power = -power;
		table = (unsigned long)g_00892370 - 8 * 12;
	}
	if (!extended)
		value[0] = 0;
	while (power) {
		int digit = power & 7;
		table += 7 * 12;
		power >>= 3;
		if (digit) {
			const unsigned short *factor = (const unsigned short *)(table + digit * 12);
			struct Factor { unsigned short parts[6]; } copy;
			if (factor[0] >= 0x8000) {
				copy = *(const Factor *)factor;
				--*(unsigned int *)(copy.parts + 1);
				factor = copy.parts;
			}
			fn_0074a4aa(value, factor);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0074a746
int fn_0074a746(int fd, long size)
{
	char zeros[4096];
	int result = 0;
	long position, end;
	if ((position = fn_0073c826(fd, 0, FILE_CURRENT)) != -1 &&
			(end = fn_0073c826(fd, 0, FILE_END)) != -1) {
		long remaining = size - end;
		if (remaining > 0) {
			memset(zeros, 0, sizeof(zeros));
			int mode = fn_0074b63d(fd, 0x8000);
			for (;;) {
				int written = fn_0073c35e(fd, zeros, remaining >= 4096 ? 4096 : remaining);
				if (written == -1) {
					if (*fn_00737762() == ERROR_ACCESS_DENIED)
						errno = EACCES;
					result = -1;
					break;
				}
				remaining -= written;
				if (remaining <= 0)
					break;
			}
			fn_0074b63d(fd, mode);
		} else if (remaining < 0) {
			fn_0073c826(fd, size, FILE_BEGIN);
			result = SetEndOfFile((HANDLE)fn_00746c80(fd)) ? 0 : -1;
			if (result == -1) {
				errno = EACCES;
				*fn_00737762() = GetLastError();
			}
		}
		fn_0073c826(fd, position, FILE_BEGIN);
		return result;
	}
	return -1;
}

// FUNCTION: STARFLEETOP 0x0074abc1
unsigned int fn_0074abc1(char *dest, unsigned int size, const char *format, const struct tm *time, void *names)
{
	unsigned int remaining = size;
	int locked;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48) {
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	} else
		locked = 0;
	char **selected = names ? (char **)names : g_00892158;
	while (remaining > 0 && *format) {
		if (*format != '%') {
			if ((g_0088ebd0[(unsigned char)*format] & 0x8000) && remaining > 1) {
				*dest++ = *format++;
				--remaining;
			}
			*dest++ = *format++;
			--remaining;
		} else {
			g_00c819f8 = 0;
			if (*++format == '#') {
				g_00c819f8 = 1;
				++format;
			}
			fn_0074acbb(*format, time, &dest, &remaining, (fn_0074b189_Strings *)selected);
			++format;
		}
	}
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	if (remaining > 0) {
		*dest = 0;
		return size - remaining;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0074acbb
void fn_0074acbb(char code, const struct tm *time, char **dest, unsigned int *remaining, fn_0074b189_Strings *names)
{
	int weekday, week, hour;
	switch (code) {
	case 'a':
		fn_0074b0aa(((char **)names)[time->tm_wday], dest, remaining);
		break;
	case 'A':
		fn_0074b0aa(((char **)names)[7 + time->tm_wday], dest, remaining);
		break;
	case 'b':
		fn_0074b0aa(((char **)names)[14 + time->tm_mon], dest, remaining);
		break;
	case 'B':
		fn_0074b0aa(((char **)names)[26 + time->tm_mon], dest, remaining);
		break;
	case 'c':
		if (g_00c819f8) {
			g_00c819f8 = 0;
			fn_0074b189(((char **)names)[41], time, dest, remaining, names);
			if (*remaining) {
				*(*dest)++ = ' ';
				--*remaining;
				fn_0074b189(((char **)names)[42], time, dest, remaining, names);
			}
		} else {
			fn_0074b189(((char **)names)[40], time, dest, remaining, names);
			if (*remaining) {
				*(*dest)++ = ' ';
				--*remaining;
				fn_0074b189(((char **)names)[42], time, dest, remaining, names);
			}
		}
		break;
	case 'd':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_mday, 2, dest, remaining);
		break;
	case 'H':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_hour, 2, dest, remaining);
		break;
	case 'I':
		g_00c819fc = g_00c819f8;
		hour = time->tm_hour % 12;
		fn_0074b0d1(hour ? hour : 12, 2, dest, remaining);
		break;
	case 'j':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_yday + 1, 3, dest, remaining);
		break;
	case 'm':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_mon + 1, 2, dest, remaining);
		break;
	case 'M':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_min, 2, dest, remaining);
		break;
	case 'p':
		if (time->tm_hour <= 11) fn_0074b0aa(((char **)names)[38], dest, remaining);
		else fn_0074b0aa(((char **)names)[39], dest, remaining);
		break;
	case 'S':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_sec, 2, dest, remaining);
		break;
	case 'U':
		g_00c819fc = g_00c819f8;
		weekday = time->tm_wday;
weekNumber:
		if (time->tm_yday < weekday)
			week = 0;
		else {
			week = time->tm_yday / 7;
			if (time->tm_yday % 7 >= weekday)
				++week;
		}
		fn_0074b0d1(week, 2, dest, remaining);
		break;
	case 'w':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_wday, 1, dest, remaining);
		break;
	case 'W':
		g_00c819fc = g_00c819f8;
		weekday = time->tm_wday == 0 ? 6 : time->tm_wday - 1;
		goto weekNumber;
	case 'x':
		if (g_00c819f8) {
			g_00c819f8 = 0;
			fn_0074b189(((char **)names)[41], time, dest, remaining, names);
		} else {
			fn_0074b189(((char **)names)[40], time, dest, remaining, names);
		}
		break;
	case 'X':
		g_00c819f8 = 0;
		fn_0074b189(((char **)names)[42], time, dest, remaining, names);
		break;
	case 'y':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1(time->tm_year % 100, 2, dest, remaining);
		break;
	case 'Y':
		g_00c819fc = g_00c819f8;
		fn_0074b0d1((time->tm_year / 100 + 19) * 100 + time->tm_year % 100, 4, dest, remaining);
		break;
	case 'Z':
	case 'z':
		fn_00740d64();
		fn_0074b0aa(g_0088f670[time->tm_isdst != 0], dest, remaining);
		break;
	case '%':
		*(*dest)++ = '%';
		--*remaining;
		break;
	}
}
