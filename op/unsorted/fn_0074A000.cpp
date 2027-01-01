void fn_0074a123(unsigned int *value);

#include <string.h>
void fn_0074a0f5(unsigned int *value);
void fn_0074a097(unsigned int *value, const unsigned int *addend);

void fn_0074a150(const char *digits, unsigned int count, unsigned int *value);

#include <fpieee.h>

// HYPOTHESIS: five 16-bit words occupy three stack slots.
// The fifth word carries the sign and exponent.
typedef char check_fp80_size[sizeof(_FP80) == 10 ? 1 : -1];

// HYPOTHESIS: All four exits return dest. Private ABI trial only.
#include <string.h>
void fn_0074a6ca(unsigned short *value, int power, int extended);
void fn_0074a4aa(unsigned short *value, const unsigned short *factor);

int fn_0074a217(_FP80 value, int precision, int flags, char *out);

int fn_0074a076(unsigned int a, unsigned int b, unsigned int *out);

extern const unsigned short g_00892210[];
extern const unsigned short g_00892370[];

#include <windows.h>
#include <errno.h>
extern unsigned char *g_00c81a20[];
extern int g_00c81b20;
unsigned long *fn_00737762();
void fn_007376e6(unsigned long error);
long fn_00746c80(int fd);
long fn_0073c826(int fd, long offset, int origin);
int fn_0073c35e(int fd, const void *buffer, unsigned int count);
int fn_0074b63d(int fd, int mode);

int fn_0074a746(int fd, long size);

#include <stdlib.h>
extern char **g_00892158;

extern "C" char *__cdecl _Getdays(void);

extern "C" char *__cdecl _Getmonths(void);

char **fn_0074a98f();

#include <time.h>
extern LONG g_00c81d4c;
extern int g_00c81d48;
extern int g_00c819f8;
extern unsigned short *g_0088ebd0;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0074acbb(char code, const struct tm *time, char **dest, unsigned int *remaining, char **names);

unsigned int fn_0074abc1(char *dest, unsigned int size, const char *format, const struct tm *time, char **names);

extern int g_00c819f8, g_00c819fc;
extern char *g_0088f670[];
void fn_00740d64();
void fn_0074b0aa(const char *text, char **dest, unsigned int *remaining);
void fn_0074b0d1(int number, int width, char **dest, unsigned int *remaining);
void fn_0074b189(const char *format, const struct tm *time, char **dest, unsigned int *remaining, char **names);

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
