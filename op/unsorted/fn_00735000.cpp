// Unit:      unsorted/fn_00735000.cpp
// Functions: 0x00735170 to 0x00735c10, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: this inline lock primitive returns the prior flag in EAX.
// VC6's imported API would emit an additional external call.
static inline int poolTakeToken(void **word)
{
	void **volatile slot = word;
	__asm
	{
		mov ecx, slot
		mov eax, 1
		xor edx, edx
		lock cmpxchg [ecx], edx
	}
}

// HYPOTHESIS: the two factory callers pass sizes, flags and a possible
// parent pool. The types of the trailing zero arguments are unknown.
char *__fastcall fn_00735250(unsigned long, unsigned long, unsigned long, unsigned long,
	char *, unsigned long, unsigned long, unsigned long, unsigned long);

// FUNCTION: STARFLEETOP 0x00735170
char *__stdcall fn_00735170(unsigned long flags)
{
	return fn_00735250(0x18, 0, 0, flags, 0, 0, 0, 0, 0);
}

// FUNCTION: STARFLEETOP 0x00735190
char *fn_00735190(char *pool)
{
	unsigned long flags = *(unsigned short *)(pool + 0x2a) | 0x4000;
	if (!(flags & 0x11))
		pool = 0;
	return fn_00735250(0x18, 0, 0, flags, pool, 0, 0, 0, 0);
}

#include <windows.h>

extern int g_00c7fe7c;
void fn_00733550();    // HYPOTHESIS: folded no-argument yield, Sleep(0).
void fn_00733610(char *pool);
int __fastcall fn_007332b0(char *pool);
void __fastcall fn_007332e0(char *pool);
char *fn_00731380();
int __fastcall fn_00733b80(void *address, int error);
unsigned long __fastcall fn_00735700(unsigned long size);

// HYPOTHESIS: the region must fit at least one fixed block.
// The previous size is returned only if the change is accepted.
// FUNCTION: STARFLEETOP 0x00735590
unsigned long __stdcall fn_00735590(char *pool, unsigned long size)
{
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return 0;
	}
	size = fn_00735700(size);
	unsigned short lockFlags = *(unsigned short *)(pool + 0x2a);
	if (lockFlags & 2)
	{
		if (lockFlags & 1)
		{
			if (!fn_007332b0(pool))
				return 0;
		}
		else
			EnterCriticalSection((CRITICAL_SECTION *)(pool + 0xa0));
		if (!(*(long *)(pool + 0xb8))++)
		{
			if (pool[0x2a] & 2)
			{
				int spins = 50;
				while (!g_00c7fe7c)
				{
					void **busy = (void **)(pool + 0xc0);
					if (*busy && poolTakeToken(busy))
						break;
					if (!spins--)
					{
						fn_00733550();
						spins = 50;
					}
				}
			}
		}
	}
	unsigned short previous;
	if (size < (unsigned long)*(unsigned short *)(pool + 0x2c) + 0x28)
		previous = 0;
	else
	{
		previous = *(unsigned short *)(pool + 0x30);
		*(unsigned short *)(pool + 0x30) = (unsigned short)size;
		*(unsigned short *)(pool + 0x32) = (unsigned short)size >> 2;
	}
	if (pool[0x2a] & 2)
	{
		if (!--*(long *)(pool + 0xb8) && !*(long *)(pool + 0xc4))
		{
			if (*(char **)(pool + 0xc8))
				fn_00733610(pool);
			*(long *)(pool + 0xc0) = 1;
		}
		if (pool[0x2a] & 1)
			fn_007332e0(pool);
		else
			LeaveCriticalSection((CRITICAL_SECTION *)(pool + 0xa0));
	}
	return previous;
}

extern unsigned long g_00c7fe98;
unsigned long fn_00732710();

// FUNCTION: STARFLEETOP 0x00735700
unsigned long __fastcall fn_00735700(unsigned long size)
{
	if (size >= 0xfff0)
		return 0xfff0;
	if (!g_00c7fe98)
		g_00c7fe98 = fn_00732710();
	unsigned long limit = g_00c7fe98;
	while (size > limit)
	{
		limit *= 2;
		if ((unsigned short)limit == 0)
			return 0xfff0;
	}
	if (limit > 0xfff0)
		return 0xfff0;
	return limit - 16;
}

// 0x00733540 jumps through the GetCurrentThreadId import at 0x007952b8.

// HYPOTHESIS: a pool cannot change the fixed block size after
// creating any type 1 region. The size is rounded up to eight bytes.
// FUNCTION: STARFLEETOP 0x00735750
int __stdcall fn_00735750(char *pool, unsigned short size)
{
	unsigned long rounded = size ? (size + 7) & 0xfff8 : 0;
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return 0;
	}
	if (*(char **)(pool + 0xd0))
		pool = *(char **)(pool + 0xd0);
	int result;
	do
	{
		unsigned short lockFlags = *(unsigned short *)(pool + 0x2a);
		if (lockFlags & 2)
		{
			if (lockFlags & 1)
			{
				if (!fn_007332b0(pool))
					return 0;
			}
			else
				EnterCriticalSection((CRITICAL_SECTION *)(pool + 0xa0));
			if (!(*(long *)(pool + 0xb8))++)
			{
				if (pool[0x2a] & 2)
				{
					int spins = 50;
					while (!g_00c7fe7c)
					{
						void **busy = (void **)(pool + 0xc0);
						if (*busy && poolTakeToken(busy))
							break;
						if (!spins--)
						{
							fn_00733550();
							spins = 50;
						}
					}
				}
			}
		}
		if (rounded < size || rounded > (unsigned short)(*(unsigned short *)(pool + 0x30) - 0x28) ||
		    rounded > 0xffff)
		{
			fn_00733b80(pool, 3);
			result = 0;
		}
		else if (*(char **)(pool + 4))
			result = 0;
		else
		{
			*(unsigned short *)(pool + 0x2c) = (unsigned short)rounded;
			result = 1;
		}
		if (pool[0x2a] & 2)
		{
			if (!--*(long *)(pool + 0xb8) && !*(long *)(pool + 0xc4))
			{
				if (*(char **)(pool + 0xc8))
					fn_00733610(pool);
				*(long *)(pool + 0xc0) = 1;
			}
			if (pool[0x2a] & 1)
				fn_007332e0(pool);
			else
				LeaveCriticalSection((CRITICAL_SECTION *)(pool + 0xa0));
		}
		pool = *(char **)(pool + 0xcc);
	} while (pool && pool != *(char **)(pool + 0xd0));
	return result;
}

unsigned long __stdcall fn_00733540();

// HYPOTHESIS: records are pairs of thread ID and nesting depth.
// FUNCTION: STARFLEETOP 0x00735b90
unsigned long *__fastcall fn_00735b90(char *stack, int create)
{
	unsigned long count = *(unsigned long *)(stack + 0xd8);
	unsigned long *entry = (unsigned long *)(stack + 0x10);
	unsigned long id = fn_00733540();
	while (count--)
	{
		if (*entry == id)
			return entry;
		entry += 2;
	}
	if (create && *(unsigned long *)(stack + 0xd8) < 25)
	{
		entry[0] = id;
		entry[1] = 0;
		++*(unsigned long *)(stack + 0xd8);
		return entry;
	}
	return 0;
}

// HYPOTHESIS: the count at +0xd8 indexes pairs of words starting at +0x10.
// FUNCTION: STARFLEETOP 0x00735bf0
void __fastcall fn_00735bf0(char *stack, unsigned long *result)
{
	int index = --*(int *)(stack + 0xd8);
	result[0] = *(unsigned long *)(stack + index * 8 + 0x10);
	result[1] = *(unsigned long *)(stack + index * 8 + 0x14);
}

// 0x0073b0f0 calls the CRT exit path with status 3.
__declspec(noreturn) void fn_0073b0f0();

// HYPOTHESIS: the last two arguments carry the shared state and the error
// report. This handler uses only the message and the choice of buttons.
// FUNCTION: STARFLEETOP 0x00735c10
int __fastcall fn_00735c10(const char *text, int retry, char *, int *)
{
	UINT flags = (retry ? MB_ABORTRETRYIGNORE : MB_OKCANCEL) |
		MB_DEFBUTTON2 | MB_ICONHAND | MB_TASKMODAL;
	MessageBeep(0);
	for (;;)
	{
		switch (MessageBoxA(0, text, "SmartHeap Library", flags))
		{
		case IDOK:
		case IDIGNORE:
			return 0;
		case IDCANCEL:
		case IDABORT:
			fn_0073b0f0();
		case IDRETRY:
			return 1;
		default:
			if (!(flags & MB_TASKMODAL))
				return 0;
			flags &= ~MB_TASKMODAL;
			flags |= MB_SYSTEMMODAL | MB_ICONHAND;
		}
	}
}
