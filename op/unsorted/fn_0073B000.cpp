#include <excpt.h>
// Inferred VC6 exception records. Opaque fields describe observed spans only.
struct Frame { void *prev, *handler; int state; };
struct Handler { unsigned flags; struct Type *type; int offset; void *code; };
struct Type { void *vptr, *spare; char name[1]; };
struct Block { int low, high, end, count; Handler *handlers; };
struct Info { unsigned magic; int states; void *map; int blocks; };
struct Conversion { int flags; Type *type; int delta[3], size; void *copy; };
struct List { int count; Conversion *items[1]; };
struct Record;
typedef int (*Forward)(Record *, Frame *, void *, void *, Info *, int, Frame *, int);
struct Thrown { unsigned flags; void *destroy; Forward forward; List *types; };
struct Record { unsigned code, flags; void *next, *address; unsigned count, magic; void *object; Thrown *info; };
struct Thread { char prefix[0x68]; void *translate; Record *current; void *context; };
struct fn_0073c023_Data;
struct EHRegistrationNode;
struct EHExceptionRecord;
struct _s_FuncInfo;
int *fn_0073c023();
void fn_0073c18b();
__declspec(noreturn) int fn_0073c12a();
void fn_0073baba(Frame *,void *,Info *,int);
void fn_0073b800(Record *,Frame *,void *,void *,Info *,char,int,Frame *);
int _CallSETranslator(EHExceptionRecord *,EHRegistrationNode *,void *,void *,const _s_FuncInfo *,int,EHRegistrationNode *);	// 0x00735fbb
const int *fn_007360e6(const int *,int,int,unsigned *,unsigned *);
void fn_0073bb58(Record *,Frame *,void *,void *,Info *,Handler *,Conversion *,Block *,int,Frame *,char);
void fn_0073bd18(Record *,Frame *,Handler *,Conversion *);
void __stdcall _UnwindNestedFrames(EHRegistrationNode *,EHExceptionRecord *);	// 0x00735ebd
void *fn_0073bbd3(Record *,Frame *,void *,Info *,void *,int,unsigned);
void __stdcall _JumpToContinuation(void *,EHRegistrationNode *);	// 0x00735e7b
int fn_007469e9(const void *, unsigned int);
#include <string.h>
void fn_0073bedc(Record *,char);
void fn_0073b9b3(Record *,Frame *,void *,void *,Info *,int,int,Frame *);
int fn_0073ba5d(Handler *,Conversion *,Thrown *);

typedef int (*fn_00731340_handler)(unsigned int);
extern fn_00731340_handler g_00c7ff10;

extern int g_00c80224;

#include <windows.h>

extern CRITICAL_SECTION *g_0088f070[];

#include <stdlib.h>

extern "C" void __cdecl _amsg_exit(int code);
void fn_0073b191(int index);

void fn_0073b130(int index);

unsigned int fn_0074633a(unsigned int value, unsigned int mask);

int fn_0073b1b8();

#include <ctype.h>
extern int g_0088eddc;
extern unsigned short *g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);	// 0x0073a6d1
extern char g_0088ede0;

int *fn_007468ce(double value, int *parts, char *digits);
void fn_00746857(char *out, int count, int *parts);
char *fn_0073b37e(char *out, int precision, int upper, int *parts, char general);

#include <string.h>
void fn_0073b620(char *text, int offset);

char *fn_0073b495(char *out, int precision, int *parts, char general);

char *fn_0073b53c(const double *value, char *out, int precision, int upper);

extern void (*g_0088e900)();
extern void (*g_0083a278[])();
extern void (*g_0083a290[])();
extern void (*g_00838000[])();
extern void (*g_0083a274[])();
void fn_0073b74b(void (**first)(), void (**last)());

void fn_0073b694(int status, int quick, int returnToCaller);

extern DWORD g_0088f150;
void fn_0073b107();
void fn_0073c010(fn_0073c023_Data *data);

// FUNCTION: STARFLEETOP 0x0073b002
fn_00731340_handler fn_0073b002()
{
	return g_00c7ff10;
}

// FUNCTION: STARFLEETOP 0x0073b008
int fn_0073b008()
{
	return g_00c80224;
}

// FUNCTION: STARFLEETOP 0x0073b107
void fn_0073b107()
{
	InitializeCriticalSection(g_0088f070[17]);
	InitializeCriticalSection(g_0088f070[13]);
	InitializeCriticalSection(g_0088f070[9]);
	InitializeCriticalSection(g_0088f070[1]);
}

// FUNCTION: STARFLEETOP 0x0073b1a6
void fn_0073b1a6()
{
	fn_0074633a(0x10000, 0x30000);
}

// FUNCTION: STARFLEETOP 0x0073b1f6
int fn_0073b1f6()
{
	HMODULE kernel = GetModuleHandleA("KERNEL32");
	if (kernel) {
		BOOL (WINAPI *present)(DWORD) = (BOOL (WINAPI *)(DWORD))GetProcAddress(kernel, "IsProcessorFeaturePresent");
		if (present)
			return present(0);
	}
	return fn_0073b1b8();
}

// FUNCTION: STARFLEETOP 0x0073b21f
void fn_0073b21f(char *text)
{
	if (tolower(*text) != 'e') {
		do {
			++text;
		} while (g_0088eddc > 1 ? _isctype(*text, 4) : g_0088ebd0[*text] & 4);
	}
	char saved = *text;
	*text++ = g_0088ede0;
	do {
		char next = *text;
		*text = saved;
		saved = next;
	} while (*text++);
}

// FUNCTION: STARFLEETOP 0x0073b31d
char *fn_0073b31d(const double *value, char *out, int precision, int upper)
{
	int parts[4];
	char digits[24];
	fn_007468ce(*value, parts, digits);
	fn_00746857(out + (parts[0] == '-') + (precision > 0), precision + 1, parts);
	fn_0073b37e(out, precision, upper, parts, 0);
	return out;
}

// FUNCTION: STARFLEETOP 0x0073b440
char *fn_0073b440(const double *value, char *out, int precision)
{
	int parts[4];
	char digits[24];
	fn_007468ce(*value, parts, digits);
	fn_00746857(out + (parts[0] == '-'), parts[1] + precision, parts);
	fn_0073b495(out, precision, parts, 0);
	return out;
}

// FUNCTION: STARFLEETOP 0x0073b495
char *fn_0073b495(char *out, int precision, int *parts, char general)
{
	int exponent = parts[1] - 1;
	if (general && exponent == precision) {
		char *last = out + exponent + (parts[0] == '-');
		*last++ = '0';
		*last = 0;
	}
	char *p = out;
	if (parts[0] == '-')
		*p++ = '-';
	if (parts[1] <= 0) {
		fn_0073b620(p, 1);
		*p++ = '0';
	} else {
		p += parts[1];
	}
	if (precision > 0) {
		fn_0073b620(p, 1);
		*p++ = g_0088ede0;
		if (parts[1] < 0) {
			if (general)
				precision = -parts[1];
			else if (precision >= -parts[1])
				precision = -parts[1];
			fn_0073b620(p, precision);
			memset(p, '0', precision);
		}
	}
	return out;
}

// FUNCTION: STARFLEETOP 0x0073b53c
char *fn_0073b53c(const double *value, char *out, int precision, int upper)
{
	int parts[4];
	char digits[24];
	fn_007468ce(*value, parts, digits);
	int initial = parts[1] - 1;
	char *start = out + (parts[0] == '-');
	fn_00746857(start, precision, parts);
	int exponent = parts[1] - 1;
	char changed;
	if (initial < exponent) changed = 1; else changed = 0;
	if (!(exponent < -4 || exponent >= precision)) {
		if (changed != 0) {
			while (*start++)
				;
			start[-2] = 0;
		}
		return fn_0073b495(out, precision, parts, 1);
	} else {
		return fn_0073b37e(out, precision, upper, parts, 1);
	}
}

// FUNCTION: STARFLEETOP 0x0073b620
void fn_0073b620(char *text, int offset)
{
	if (offset)
		memmove(text + offset, text, strlen(text) + 1);
}

// FUNCTION: STARFLEETOP 0x0073b645
void fn_0073b645()
{
	if (g_0088e900)
		g_0088e900();
	fn_0073b74b(g_0083a278, g_0083a290);
	fn_0073b74b(g_00838000, g_0083a274);
}

// FUNCTION: STARFLEETOP 0x0073b672
void fn_0073b672(int status)
{
	fn_0073b694(status, 0, 0);
}

// FUNCTION: STARFLEETOP 0x0073b739
void fn_0073b739()
{
	fn_0073b130(13);
}

// FUNCTION: STARFLEETOP 0x0073b742
void fn_0073b742()
{
	fn_0073b191(13);
}

// FUNCTION: STARFLEETOP 0x0073b74b
void fn_0073b74b(void (**first)(), void (**last)())
{
	for (; first < last; first++) {
		if (*first)
			(*first)();
	}
}

// FUNCTION: STARFLEETOP 0x0073b765
int fn_0073b765(Record *e, Frame *frame, void *ctx, void *disp, Info *info, int depth, Frame *marker, unsigned char nested)
{
	if (info->magic != 0x19930520)
		fn_0073c18b();
	if (e->flags & 0x66) {
		if (info->states && !depth)
			fn_0073baba(frame, disp, info, -1);
	} else if (info->blocks) {
		if (e->code == 0xe06d7363 && e->magic > 0x19930520 && e->info->forward)
			return e->info->forward(e, frame, ctx, disp, info, depth, marker, nested);
		fn_0073b800(e, frame, ctx, disp, info, nested, depth, marker);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x0073b800
void fn_0073b800(Record *e, Frame *frame, void *ctx, void *disp, Info *info, char nested, int depth, Frame *marker)
{
	char rethrow = 0;
	int state = frame->state;
	if (state < -1 || state >= info->states)
		fn_0073c18b();
	if (e->code == 0xe06d7363 && e->count == 3 && e->magic == 0x19930520 && !e->info) {
		if (!((Thread *)fn_0073c023())->current)
			return;
		e = ((Thread *)fn_0073c023())->current;
		ctx = ((Thread *)fn_0073c023())->context;
		rethrow = 1;
		if (!fn_007469e9(e, 1))
			fn_0073c18b();
		if (e->code == 0xe06d7363 && e->count == 3 && e->magic == 0x19930520 && !e->info)
			fn_0073c18b();
	}
	if (e->code == 0xe06d7363 && e->count == 3 && e->magic == 0x19930520) {
		unsigned i, end;
		Block *block = (Block *)fn_007360e6((const int *)info, depth, state, &i, &end);
		for (; i < end; ++i, ++block) {
			if (block->low > state || state > block->high)
				continue;
			Handler *handler = block->handlers;
			for (int j = block->count; j > 0; --j, ++handler) {
				List *types = e->info->types;
				Conversion **item = types->items;
				for (int k = types->count; k > 0; --k, ++item)
					if (fn_0073ba5d(handler, *item, e->info)) {
						fn_0073bb58(e, frame, ctx, disp, info, handler, *item, block, depth, marker, rethrow);
						goto next;
					}
			}
next:		;
		}
		if (nested)
			fn_0073bedc(e, 1);
		return;
	} else if (!nested)
		fn_0073b9b3(e, frame, ctx, disp, info, state, depth, marker);
	else
		fn_0073c12a();
}

// MATCH-ONLY: the volatile reads in 0x0073b9b3 keep the original's two loads from the block, count
// before handlers.
// FUNCTION: STARFLEETOP 0x0073b9b3
void fn_0073b9b3(Record *e, Frame *frame, void *ctx, void *disp, Info *info, int state, int depth, Frame *marker)
{
	if (((Thread *)fn_0073c023())->translate && _CallSETranslator((EHExceptionRecord *)e,
			(EHRegistrationNode *)frame, ctx, disp, (const _s_FuncInfo *)info, depth, (EHRegistrationNode *)marker))
		return;
	unsigned i, end;
	Block *block = (Block *)fn_007360e6((const int *)info, depth, state, &i, &end);
	for (; i < end; ++i, ++block) {
		if (state >= block->low && state <= block->high) {
			int count = ((volatile Block *)block)->count;
			Handler *handlers = ((volatile Block *)block)->handlers;
			Handler *limit = handlers + count;
			if (!limit[-1].type || !limit[-1].type->name[0])
				fn_0073bb58(e, frame, ctx, disp, info, limit - 1, 0, block, depth, marker, 1);
		}
	}
}

// FUNCTION: STARFLEETOP 0x0073ba5d
int fn_0073ba5d(Handler *handler, Conversion *type, Thrown *info)
{
	const char *wanted = (const char *)handler->type;
	if (!wanted || !wanted[8])
		return 1;
	const char *actual = (const char *)type->type;
	if (wanted != actual && strcmp(wanted + 8, actual + 8))
		return 0;
	if ((type->flags & 2) && !(handler->flags & 8))
		return 0;
	if ((info->flags & 1) && !(handler->flags & 1))
		return 0;
	if ((info->flags & 2) && !(handler->flags & 2))
		return 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x0073bb58
void fn_0073bb58(Record *e, Frame *frame, void *ctx, void *disp, Info *info,
	Handler *handler, Conversion *conv, Block *block, int depth, Frame *marker, char rethrow)
{
	if (conv)
		fn_0073bd18(e, frame, handler, conv);
	if (!marker)
		_UnwindNestedFrames((EHRegistrationNode *)frame, (EHExceptionRecord *)e);
	else
		_UnwindNestedFrames((EHRegistrationNode *)marker, (EHExceptionRecord *)e);
	fn_0073baba(frame, disp, info, block->low);
	frame->state = block->high + 1;
	void *resume = fn_0073bbd3(e, frame, ctx, info, handler->code, depth, 0x100);
	if (resume)
		_JumpToContinuation(resume, (EHRegistrationNode *)frame);
}

// FUNCTION: STARFLEETOP 0x0073bcee
int fn_0073bcee(const unsigned int **exception)
{
	const unsigned int *record = *exception;
	return record[0] == 0xe06d7363 && record[4] == 3 && record[5] == 0x19930520 && !record[7];
}

// FUNCTION: STARFLEETOP 0x0073bf43
char *fn_0073bf43(char *object, const int *offsets)
{
	char *result = object + offsets[0];
	int displacement = offsets[1];
	if (displacement >= 0) {
		char *table = *(char **)(object + displacement);
		result += *(int *)(table + offsets[2]) + displacement;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0073bfbc
int fn_0073bfbc()
{
	fn_0073b107();
	g_0088f150 = TlsAlloc();
	if (g_0088f150 == TLS_OUT_OF_INDEXES)
		return 0;
	int *data = (int *)calloc(1, 0x74);
	if (!data || !TlsSetValue(g_0088f150, data))
		return 0;
	fn_0073c010((fn_0073c023_Data *)data);
	data[0] = GetCurrentThreadId();
	data[1] = -1;
	return 1;
}
