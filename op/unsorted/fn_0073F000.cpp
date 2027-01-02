#include <math.h>
int fn_0073f470(int);
unsigned int fn_0073f623(unsigned int, unsigned int);
void fn_0073f448(int);
struct Words { unsigned low, high; };
struct MathError { int type; char *name; Words arg1, arg2, retval; };

double fn_0073f545(double value, int *exponent);

#include <errno.h>

extern int g_0088f2f8[];

int fn_0073f495(unsigned char status);

double fn_0073f4c2(double value, int exponent);

int fn_0073f4eb(double value);

#include <windows.h>
#include <string.h>
extern int g_00c81b24;
extern int g_00c81d44;
extern unsigned char g_00c81b40[];
extern unsigned char g_00c81c41[];
extern int g_00c7fff8;
extern int g_00c81b3c;
extern unsigned short g_00c81b30[6];
extern unsigned char g_00c81c40[257];
void fn_0073b130(int index);
void fn_0073b191(int index);
int fn_0073f849(int codePage);
int fn_0073f893(int codePage);
void fn_0073f8c6();
void fn_0073f8ef();

int fn_0073f69c(int codePage);

extern int g_00c7ffec;

int fn_00745f7c(DWORD type, const char *src, int length, unsigned short *out, int codePage, int locale, int strict);
int fn_0073ebbb(LCID locale, DWORD flags, const char *src, int length, char *dst, int size, int codePage, int strict);

extern int g_00c81d54;

char *fn_0073faa0(char *out, const char *src, unsigned int count);

#include <time.h>
extern int g_0088f7e8[];
extern int g_0088f5e4, g_0088f5e8, g_0088f5ec;
void fn_00740d64();
int fn_00741019(struct tm *time);

#include <direct.h>
#include <stdlib.h>
#include <new>
void fn_007376e6(unsigned long error);

#include <ctype.h>

char *fn_007484d0(const char *text, const char *reject);

char *fn_0073fef4(const char *text, const char *reject);

// MATCH-ONLY: 0x0073f3c0 copies each of its three numbers as two words, as the original does.
// FUNCTION: STARFLEETOP 0x0073f3c0
double fn_0073f3c0(int type, int code, double a, double b, double value, unsigned int control)
{
	union { MathError parts; _exception original; } error;
	MathError &e = error.parts;
	if (e.name = (char *)fn_0073f470(code)) {
		e.arg1 = *(Words *)&a;
		e.arg2 = *(Words *)&b;
		e.type = type;
		e.retval = *(Words *)&value;
		fn_0073f623(control, 0xffff);
		if (!_matherr(&error.original))
			fn_0073f448(type);
		return error.original.retval;
	}
	fn_0073f623(control, 0xffff);
	fn_0073f448(type);
	return value;
}

// FUNCTION: STARFLEETOP 0x0073f448
void fn_0073f448(int type)
{
	switch (type) {
	case 1:
		errno = EDOM;
		break;
	case 2:
	case 3:
		errno = ERANGE;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0073f470
int fn_0073f470(int code)
{
	for (int i = 0; i < 27; i++) {
		if (g_0088f2f8[2 * i] == code)
			return g_0088f2f8[2 * i + 1];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073f495
int fn_0073f495(unsigned char status)
{
	int result;
	if (status & 0x20)
		result = 5;
	else if (status & 8)
		result = 1;
	else if (status & 4)
		result = 2;
	else if (status & 1)
		result = 3;
	else if (status & 2)
		result = 4;
	else
		result = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x0073f4c2
double fn_0073f4c2(double value, int exponent)
{
	unsigned short *words = (unsigned short *)&value;
	double result = value;
	((unsigned short *)&result)[3] = (unsigned short)((words[3] & 0x800f) | (((unsigned)exponent + 1022) << 4));
	return result;
}

// FUNCTION: STARFLEETOP 0x0073f4eb
int fn_0073f4eb(double value)
{
	unsigned int *words = (unsigned int *)&value;
	if (words[1] == 0x7ff00000 && !words[0])
		return 1;
	if (words[1] == 0xfff00000 && !words[0])
		return 2;
	unsigned short top = ((unsigned short *)&value)[3];
	if ((top & 0x7ff8) == 0x7ff8)
		return 3;
	if ((top & 0x7ff8) == 0x7ff0 && ((words[1] & 0x7ffff) || words[0]))
		return 4;
	return 0;
}

// MATCH-ONLY: the volatile parameter and the volatile read of the result keep the order of the last
// loads in 0x0073f545: the pointer, the result, then the store.
// FUNCTION: STARFLEETOP 0x0073f545
double fn_0073f545(double value, int *volatile exponent)
{
	int power;
	double result;
	if (value == 0.0) {
		result = 0.0;
		power = 0;
	} else {
		unsigned int *bits = (unsigned int *)&value;
		if (!(((unsigned short *)&value)[3] & 0x7ff0) && ((bits[1] & 0xfffff) || bits[0])) {
			power = -1021;
			int negative = value < 0.0 ? 1 : 0;
			while (!(((unsigned char *)&value)[6] & 0x10)) {
				bits[1] <<= 1;
				if (((unsigned char *)&value)[3] & 0x80)
					bits[1] |= 1;
				bits[0] <<= 1;
				--power;
			}
			((unsigned short *)&value)[3] &= ~0x10;
			if (negative)
				((unsigned char *)&value)[7] |= 0x80;
			result = fn_0073f4c2(value, 0);
		} else {
			result = fn_0073f4c2(value, 0);
			power = (short)((((unsigned short *)&value)[3] >> 4) & 0x7ff) - 1022;
		}
	}
	int *out = exponent;
	double fraction = *(volatile double *)&result;
	*out = power;
	return fraction;
}

// FUNCTION: STARFLEETOP 0x0073f849
int fn_0073f849(int codePage)
{
	g_00c7fff8 = 0;
	if (codePage == -2) {
		g_00c7fff8 = 1;
		return GetOEMCP();
	}
	if (codePage == -3) {
		g_00c7fff8 = 1;
		return GetACP();
	}
	if (codePage == -4) {
		g_00c7fff8 = 1;
		return g_00c7ffec;
	}
	return codePage;
}

// FUNCTION: STARFLEETOP 0x0073f893
int fn_0073f893(int codePage)
{
	switch (codePage) {
	case 932:
		return 0x411;
	case 936:
		return 0x804;
	case 949:
		return 0x412;
	case 950:
		return 0x404;
	default:
		return 0;
	}
}

// FUNCTION: STARFLEETOP 0x0073f8c6
void fn_0073f8c6()
{
	int i;
	for (i = 0; i < 257; ++i)
		g_00c81c40[i] = 0;
	g_00c81b24 = 0;
	g_00c81b3c = 0;
	g_00c81d44 = 0;
	for (i = 0; i < 6; ++i)
		g_00c81b30[i] = 0;
}

// FUNCTION: STARFLEETOP 0x0073f8ef
void fn_0073f8ef()
{
	CPINFO info;
	unsigned int i;
	if (GetCPInfo(g_00c81b24, &info) == TRUE) {
		unsigned char chars[256];
		unsigned char lower[256];
		unsigned char upper[256];
		unsigned short types[256];
		for (i = 0; i < 256; i++)
			chars[i] = (unsigned char)i;
		chars[0] = ' ';
		for (unsigned char *range = info.LeadByte; range[0]; range += 2) {
			for (i = range[0]; i <= range[1]; i++)
				chars[i] = ' ';
		}
		fn_00745f7c(CT_CTYPE1, (char *)chars, 256, types, g_00c81b24, g_00c81d44, 0);
		fn_0073ebbb(g_00c81d44, LCMAP_LOWERCASE, (char *)chars, 256, (char *)lower, 256, g_00c81b24, 0);
		fn_0073ebbb(g_00c81d44, LCMAP_UPPERCASE, (char *)chars, 256, (char *)upper, 256, g_00c81b24, 0);
		for (i = 0; i < 256; i++) {
			if (types[i] & C1_UPPER) {
				g_00c81c41[i] |= 0x10;
				g_00c81b40[i] = lower[i];
			} else if (types[i] & C1_LOWER) {
				g_00c81c41[i] |= 0x20;
				g_00c81b40[i] = upper[i];
			} else {
				g_00c81b40[i] = 0;
			}
		}
	} else {
		for (i = 0; i < 256; i++) {
			if (i >= 'A' && i <= 'Z') {
				g_00c81c41[i] |= 0x10;
				g_00c81b40[i] = (unsigned char)(i + 32);
			} else if (i >= 'a' && i <= 'z') {
				g_00c81c41[i] |= 0x20;
				g_00c81b40[i] = (unsigned char)(i - 32);
			} else {
				g_00c81b40[i] = 0;
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0073fa74
extern "C" int __cdecl _getmbcp()
{
	return g_00c81b3c ? g_00c81b24 : 0;
}

// FUNCTION: STARFLEETOP 0x0073fa84
void fn_0073fa84()
{
	if (!g_00c81d54) {
		fn_0073f69c(-3);
		g_00c81d54 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x0073faa0
char *fn_0073faa0(char *out, const char *src, unsigned int count)
{
	char *saved = out;
	if (!g_00c81b3c) {
		return strncpy(out, src, count);
	} else {
		fn_0073b130(25);
		while (count) {
			--count;
			unsigned char c = *src;
			if (g_00c81c41[c] & 4) {
				*out = c;
				++out;
				++src;
				if (!count) {
					out[-1] = 0;
					break;
				}
				--count;
				if (!(*out++ = *src++)) {
					out[-2] = 0;
					break;
				}
			} else {
				*out = c;
				++out;
				++src;
				if (!c) break;
			}
		}
		while (count--)
			*out++ = 0;
		fn_0073b191(25);
	}
	return saved;
}

// FUNCTION: STARFLEETOP 0x0073fb3a
extern "C" int __cdecl _mbsicmp(const unsigned char *left, const unsigned char *right)
{
	if (!g_00c81b3c)
		return stricmp((const char *)left, (const char *)right);
	fn_0073b130(25);
	unsigned short a, b, code;
	unsigned char mapped[4];
	do {
		code = *left++;
		if (g_00c81c41[(unsigned char)code] & 4) {
			if (!*left) {
				a = 0;
			} else {
				int n = fn_0073ebbb(g_00c81d44, LCMAP_UPPERCASE, (const char *)left - 1, 2,
						(char *)mapped, 2, g_00c81b24, 1);
				if (n == 1)
					a = mapped[0];
				else if (n == 2)
					a = (unsigned short)((unsigned short)mapped[0] << 8) + (unsigned short)mapped[1];
				else {
					fn_0073b191(25);
					return 0x7fffffff;
				}
				++left;
			}
		} else {
			unsigned int c = code;
			a = (g_00c81c41[c] & 0x10) == 0x10 ? g_00c81b40[c] : c;
		}
		code = *right++;
		if (g_00c81c41[(unsigned char)code] & 4) {
			if (!*right) {
				b = 0;
			} else {
				int n = fn_0073ebbb(g_00c81d44, LCMAP_UPPERCASE, (const char *)right - 1, 2,
						(char *)mapped, 2, g_00c81b24, 1);
				if (n == 1)
					b = mapped[0];
				else if (n == 2)
					b = (unsigned short)((unsigned short)mapped[0] << 8) + (unsigned short)mapped[1];
				else {
					fn_0073b191(25);
					return 0x7fffffff;
				}
				++right;
			}
		} else {
			unsigned int c = code;
			b = (g_00c81c41[c] & 0x10) == 0x10 ? g_00c81b40[c] : c;
		}
		if (a != b) {
			fn_0073b191(25);
			return a > b ? 1 : -1;
		}
	} while (a);
	fn_0073b191(25);
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073fccf
long fn_0073fccf(int year, int month, int date, int hour, int minute, int second, int dst)
{
	year -= 1900;
	if (year < 70 || year > 138)
		return -1;
	int day = g_0088f7e8[month] + date;
	if (!(year & 3) && month > 2)
		++day;
	fn_00740d64();
	struct tm time;
	unsigned long result = (((year * 365 + (day + ((year - 1) >> 2))) * 24UL + hour) *
			60 + minute) * 60 + g_0088f5e4 + second + 0x7c558180;
	time.tm_yday = day;
	time.tm_year = year;
	time.tm_hour = hour;
	time.tm_mon = month - 1;
	if (dst == 1 || (dst == -1 && g_0088f5e8 && fn_00741019(&time)))
		result += g_0088f5ec;
	return result;
}

// FUNCTION: STARFLEETOP 0x0073fd91
char *fn_0073fd91(char *out, const char *path, unsigned int size)
{
	if (!path || !*path)
		return getcwd(out, size);
	char *buffer = out;
	if (!buffer) {
		buffer = (char *)malloc(MAX_PATH);
		if (!buffer) {
			errno = ENOMEM;
			return 0;
		}
		size = MAX_PATH;
	}
	char *filePart;
	DWORD length = GetFullPathNameA(path, size, buffer, &filePart);
	if (length >= size) {
		if (!out)
			::operator delete(buffer);
		errno = ERANGE;
		return 0;
	}
	if (!length) {
		if (!out)
			::operator delete(buffer);
		fn_007376e6(GetLastError());
		return 0;
	}
	return buffer;
}

// FUNCTION: STARFLEETOP 0x0073fe36
int fn_0073fe36()
{
	char path[MAX_PATH];
	int drive = 0;
	if (GetCurrentDirectoryA(sizeof(path), path) && path[1] == ':')
		drive = toupper((unsigned char)path[0]) - '@';
	return drive;
}

// FUNCTION: STARFLEETOP 0x0073fe79
unsigned int fn_0073fe79(unsigned int ch)
{
	if (ch > 0xff) {
		char src[2];
		unsigned char dst[4];
		src[0] = (char)(ch >> 8);
		src[1] = (char)ch;
		if ((g_00c81c41[(unsigned char)src[0]] & 4) &&
				fn_0073ebbb(g_00c81d44, LCMAP_LOWERCASE, src, 2, (char *)dst, 2, g_00c81b24, 1))
			return (dst[0] << 8) + dst[1];
	} else if ((g_00c81c41[ch] & 0x10) == 0x10) {
		return g_00c81b40[ch];
	}
	return ch;
}

// MATCH-ONLY: the volatile read makes 0x0073fef4 test the character in memory at the loop head, as the
// original does.
// FUNCTION: STARFLEETOP 0x0073fef4
char *fn_0073fef4(const char *text, const char *reject)
{
	if (!g_00c81b3c)
		return fn_007484d0(text, reject);
	fn_0073b130(25);
	while (*(const volatile char *)text) {
		const char *p = reject;
		while (*p) {
			unsigned char c = *p;
			if (g_00c81c41[c] & 4) {
				if ((c == (unsigned char)*text && p[1] == text[1]) || !p[1])
					break;
				++p;
			} else if (c == (unsigned char)*text) {
				break;
			}
			++p;
		}
		if (*p)
			break;
		if ((g_00c81c41[(unsigned char)*text] & 4) && !*++text)
			break;
		++text;
	}
	fn_0073b191(25);
	return *text ? (char *)text : 0;
}
