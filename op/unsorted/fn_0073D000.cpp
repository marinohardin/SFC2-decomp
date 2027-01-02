extern int g_0088eddc;
extern unsigned short *g_0088ebd0;
int fn_0073a6d1(int ch, int mask);

// FUNCTION: STARFLEETOP 0x0073d580
int fn_0073d580(int ch)
{
	if (!(g_0088eddc > 1 ? fn_0073a6d1(ch, 4) : g_0088ebd0[ch] & 4))
		ch = (ch & ~0x20) - 7;
	return ch;
}

#include <stdio.h>

int fn_0073c52d(FILE *stream);

// FUNCTION: STARFLEETOP 0x0073d5b7
int fn_0073d5b7(FILE *stream)
{
	return --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : fn_0073c52d(stream);
}

#include <stdio.h>

int fn_00736a82(int ch, FILE* stream);

// FUNCTION: STARFLEETOP 0x0073d5d1
void fn_0073d5d1(int ch, FILE *stream)
{
	if (ch != EOF)
		fn_00736a82(ch, stream);
}

#include <stdio.h>
#include <ctype.h>
int fn_0073d5b7(FILE *stream);

// FUNCTION: STARFLEETOP 0x0073d5e8
int fn_0073d5e8(int *count, FILE *stream)
{
	int ch;
	do {
		++*count;
		ch = fn_0073d5b7(stream);
	} while (isspace(ch));
	return ch;
}

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
extern const signed char g_007bbe40[];
extern unsigned short *g_0088ebd0;
extern char *g_0088f164;
extern unsigned short *g_0088f168;
extern char *(*g_0088f130)(const double *, char *, int, int, int);
extern void (*g_0088f134)(char *);
extern void (*g_0088f13c)(char *);
int fn_0073ddeb(va_list *args);
short fn_0073de08(va_list *args);
__int64 fn_0073ddf8(va_list *args);
void fn_0073dd4d(int ch, FILE *stream, int *count);
void fn_0073dd82(int ch, int repeats, FILE *stream, int *count);
void fn_0073ddb3(const char *text, int length, FILE *stream, int *count);
int fn_00746f7f(char *dest, unsigned short ch);

int fn_0073d60c(FILE *stream, const char *format, va_list args);


#include <stdio.h>
int fn_0073c1e1(int ch, FILE *stream);

// FUNCTION: STARFLEETOP 0x0073dd4d
void fn_0073dd4d(int ch, FILE *stream, int *count)
{
	if ((--stream->_cnt >= 0 ? (unsigned char)(*stream->_ptr++ = (char)ch)
				: fn_0073c1e1(ch, stream)) == EOF)
		*count = -1;
	else
		++*count;
}

#include <stdio.h>
void fn_0073dd4d(int ch, FILE *stream, int *count);

// FUNCTION: STARFLEETOP 0x0073dd82
void fn_0073dd82(int ch, int repeats, FILE *stream, int *count)
{
	while (repeats-- > 0) {
		fn_0073dd4d(ch, stream, count);
		if (*count == -1)
			break;
	}
}

#include <stdio.h>
void fn_0073dd4d(int ch, FILE *stream, int *count);

// FUNCTION: STARFLEETOP 0x0073ddb3
void fn_0073ddb3(const char *text, int length, FILE *stream, int *count)
{
	while (length-- > 0) {
		fn_0073dd4d(*text++, stream, count);
		if (*count == -1)
			break;
	}
}

// FUNCTION: STARFLEETOP 0x0073ddeb
int fn_0073ddeb(va_list *args)
{
	return va_arg(*args, int);
}

#include <stdarg.h>

// FUNCTION: STARFLEETOP 0x0073ddf8
__int64 fn_0073ddf8(va_list *args)
{
	return va_arg(*args, __int64);
}

// FUNCTION: STARFLEETOP 0x0073de08
short fn_0073de08(va_list *args)
{
	return va_arg(*args, short);
}

int fn_00747041(unsigned short *value, const char **end, const char *text,
	int scale, int decimals, int mode, int flags);
int fn_007467d1(unsigned short *value, double *result);

int *fn_0073de16(int *out, const char *text);

// FUNCTION: STARFLEETOP 0x0073de16
int *fn_0073de16(int *out, const char *text)
{
	unsigned short value[6];
	const char *end;
	union { double number; int bits[2]; } result;
	int status = 0;
	int flags = fn_00747041(value, &end, text, 0, 0, 0, 0);
	if (flags & 4) {
		status = 0x200;
		result.bits[1] = result.bits[0] = 0;
	} else {
		int conversion = fn_007467d1(value, &result.number);
		if ((flags & 2) || conversion == 1)
			status = 0x80;
		if ((flags & 1) || conversion == 2)
			status |= 0x100;
	}
	out[1] = end - text;
	out[0] = status;
	*(double *)(out + 4) = result.number;
	return out;
}
