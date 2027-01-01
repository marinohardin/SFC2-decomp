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
