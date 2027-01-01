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
