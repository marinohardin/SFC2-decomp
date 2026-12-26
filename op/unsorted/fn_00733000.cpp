// Unit:      unsorted/fn_00733000.cpp
// Functions: 0x007330b0 to 0x00733ea0, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

extern HANDLE g_00c7fe60;

extern CRITICAL_SECTION g_00c7fe38;

extern char *g_00c7fe68;
extern int g_00c7fe58;
extern int g_00c7fe5c;
extern CRITICAL_SECTION g_00c819e0;
extern HANDLE g_00c7fe64;
int fn_00733340(CRITICAL_SECTION *section, int *initialized);
void __fastcall fn_00732390(void *memory);

// HYPOTHESIS: unlink the record from a circular list. Closing the shared
// mutex is only necessary when removing the sole member.
// FUNCTION: STARFLEETOP 0x007330b0
void __fastcall fn_007330b0(char *record)
{
	if (record == g_00c7fe68)
	{
		if (record == *(char **)(record + 0x10))
		{
			if (!fn_00733340(&g_00c819e0, &g_00c7fe58))
				return;
			if (g_00c7fe64 && WaitForSingleObject(g_00c7fe64, INFINITE) != WAIT_OBJECT_0)
				return;
			++g_00c7fe5c;
			ReleaseMutex(g_00c7fe64);
			CloseHandle(g_00c7fe64);
			g_00c7fe64 = 0;
			--g_00c7fe5c;
			LeaveCriticalSection(&g_00c819e0);
			g_00c7fe68 = 0;
		}
		else
			g_00c7fe68 = *(char **)(record + 0x10);
	}
	*(char **)(*(char **)(record + 0x14) + 0x10) = *(char **)(record + 0x10);
	*(char **)(*(char **)(record + 0x10) + 0x14) = *(char **)(record + 0x14);
	fn_00732390(record);
}

// HYPOTHESIS: the handle and initialization flag are stored separately.
// FUNCTION: STARFLEETOP 0x00733190
int __fastcall fn_00733190(HANDLE *mutex, const char *name, int *initialized)
{
	if (!*initialized)
	{
		*mutex = CreateMutexA(0, FALSE, name);
		*initialized = 1;
	}
	WaitForSingleObject(*mutex, INFINITE);
	return 1;
}

// HYPOTHESIS: the pool address is combined with the thread ID to seed the name.
// FUNCTION: STARFLEETOP 0x00733250
void __fastcall fn_00733250(char *pool, char *name)
{
	srand(GetCurrentThreadId() ^ (unsigned int)pool);
	sprintf(name, "SHI%lX", (unsigned long)(rand() * rand()));
}

// FUNCTION: STARFLEETOP 0x00733300
int fn_00733300()
{
	InitializeCriticalSection(&g_00c7fe38);
	EnterCriticalSection(&g_00c7fe38);
	return 1;
}

// FUNCTION: STARFLEETOP 0x00733320
void fn_00733320()
{
	LeaveCriticalSection(&g_00c7fe38);
	DeleteCriticalSection(&g_00c7fe38);
}

extern CRITICAL_SECTION g_00c819c0;
extern int g_0088e2bc;
void fn_00733500();

// FUNCTION: STARFLEETOP 0x00733340
int fn_00733340(CRITICAL_SECTION *section, int *initialized)
{
	if (!*initialized)
	{
		InitializeCriticalSection(section);
		*initialized = 1;
	}
	EnterCriticalSection(section);
	return 1;
}

extern int g_00c7fe54;
extern CRITICAL_SECTION g_00c81980;
int fn_00733430(char *pool);

// FUNCTION: STARFLEETOP 0x00733370
int fn_00733370()
{
	int result = 1;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	if (g_0088e2bc == -1)
	{
		InitializeCriticalSection(&g_00c819c0);
		g_0088e2bc = 0;
	}
	LeaveCriticalSection(&g_00c81980);
	EnterCriticalSection(&g_00c819c0);
	if (g_0088e2bc++ == 0 && !fn_00733430(0))
		result = 0;
	LeaveCriticalSection(&g_00c819c0);
	return result;
}

// FUNCTION: STARFLEETOP 0x00733400
void fn_00733400()
{
	EnterCriticalSection(&g_00c819c0);
	if (--g_0088e2bc == 0)
		fn_00733500();
	LeaveCriticalSection(&g_00c819c0);
}

extern char *g_00c7fe6c;

// HYPOTHESIS: a timed-out pool goes on a waiting list at +0x1f8.
// FUNCTION: STARFLEETOP 0x00733430
int fn_00733430(char *pool)
{
	int result = 1;
	DWORD timeout = pool && !(pool[0x2a] & 0x10) ? 1000 : INFINITE;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	if (!g_00c7fe60)
	{
		g_00c7fe60 = CreateEventA(0, FALSE, TRUE, 0);
		if (!g_00c7fe60)
			result = 0;
	}
	LeaveCriticalSection(&g_00c81980);
	if (result && WaitForSingleObject(g_00c7fe60, timeout) == WAIT_TIMEOUT && pool)
	{
		if (!fn_00733340(&g_00c81980, &g_00c7fe54))
			return 0;
		*(char **)(pool + 0x1f8) = g_00c7fe6c;
		g_00c7fe6c = pool;
		LeaveCriticalSection(&g_00c81980);
		result = -1;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00733500
void fn_00733500()
{
	SetEvent(g_00c7fe60);
}

// HYPOTHESIS: the entry size is 36 bytes. Entry two has a separate address.
extern char g_007bbb84[];
extern char g_0088e474[][36];

extern DWORD g_00c7fe74;

extern DWORD g_00c7fe70;

// FUNCTION: STARFLEETOP 0x00733510
DWORD fn_00733510()
{
	if (!g_00c7fe70)
	{
		SYSTEM_INFO info;
		GetSystemInfo(&info);
		g_00c7fe70 = info.dwNumberOfProcessors;
	}
	return g_00c7fe70;
}

// FUNCTION: STARFLEETOP 0x00733560
int fn_00733560()
{
	if (!g_00c7fe74)
		g_00c7fe74 = GetVersion();
	return g_00c7fe74 < 0x80000000UL;
}

extern int g_00c7fe7c;

// MATCH-ONLY: VC6 has no inline compare-exchange intrinsic for this
// target. Use the original locked operation, returning the old value.
static inline void *poolCompareExchange(void **slot, void *value, void *expected)
{
	__asm
	{
		mov ecx, slot
		mov edx, value
		mov eax, expected
		lock cmpxchg [ecx], edx
	}
}

// HYPOTHESIS: a drain in this thread precludes a deferred free.
// The original inlines both atomic comparisons as lock cmpxchg.
// FUNCTION: STARFLEETOP 0x00733580
int fn_00733580(char *pool, char *block)
{
	if (g_00c7fe7c)
		return 0;
	void **busy = (void **)(pool + 0xc0);
	if (*busy && poolCompareExchange(busy, 0, (void *)1))
		return 0;
	if (*(DWORD *)(pool + 0xc4) && *(DWORD *)(pool + 0xc4) == GetCurrentThreadId())
		return 0;
	void **head = (void **)(pool + 0xc8);
	void *old;
	do
	{
		old = *head;
		*(void **)block = old;
	} while (poolCompareExchange(head, block, old) != old);
	return 1;
}

int __stdcall fn_00730740(char *block);

// HYPOTHESIS: +0xc8 is the head of the deferred-free chain. The current
// thread's ID is recorded at +0xc4 while draining the chain.
// FUNCTION: STARFLEETOP 0x00733610
void fn_00733610(char *pool)
{
	char *block = (char *)InterlockedExchange((LONG *)(pool + 0xc8), 0);
	*(DWORD *)(pool + 0xc4) = GetCurrentThreadId();
	while (block)
	{
		char *next = *(char **)block;
		fn_00730740(block);
		block = next;
	}
	*(DWORD *)(pool + 0xc4) = 0;
}

extern int g_0088e440;
extern char g_0088e444[];
extern char g_0088e460[];
extern int g_00c7fe78;
extern CRITICAL_SECTION g_00c819a0;
extern DWORD (WINAPI *g_00c7fe84)(LPCRITICAL_SECTION section, DWORD count);
extern unsigned long g_0088e330[67];

// HYPOTHESIS: optional spin counts are obtained from KERNEL32 at run
// time. Pool slots are indexed by the current thread ID modulo 67.
// FUNCTION: STARFLEETOP 0x00733a00
int fn_00733a00(char *pool)
{
	*(char **)(pool + 0xc8) = 0;
	*(volatile int *)(pool + 0xc0) = 1;
	unsigned short mode = *(volatile unsigned short *)(pool + 0x2a);
	*(volatile int *)(pool + 0xc4) = 0;
	if (!(mode & 2))
	{
		*(char **)(pool + 0xcc) = *(char **)(pool + 0xd0) = pool;
		return 0;
	}
	if (!(mode & 0x4000))
	{
		if (g_0088e440)
		{
			g_00c7fe78 = fn_00733510();
			g_00c7fe84 = (DWORD (WINAPI *)(LPCRITICAL_SECTION, DWORD))
				GetProcAddress(GetModuleHandleA(g_0088e460), g_0088e444);
			InitializeCriticalSection(&g_00c819a0);
			if (g_00c7fe78 > 1)
			{
				g_00c7fe7c = 1;
				*(long *)(pool + 0x1ec) = *(long *)(pool + 0x1f0) = 1;
				g_00c7fe84 = 0;
			}
			else if (g_00c7fe84)
			{
				g_00c7fe84(&g_00c81980, 4000);
				g_00c7fe84(&g_00c819a0, 100);
			}
			g_0088e440 = 0;
		}
		if (!g_00c7fe7c)
		{
			int i = g_00c7fe78 * 2;
			if (i > 66)
				i = 66;
			*(long *)(pool + 0x1ec) = g_0088e330[i];
			*(long *)(pool + 0x1f0) = g_0088e330[3];
		}
		*(long *)(pool + 0x1f4) = 0;
		char **slot = (char **)(pool + 0xd4) + GetCurrentThreadId() % 67;
		*slot = pool;
		*(DWORD *)(pool + 0x1e0) = GetCurrentThreadId();
		*(char ***)(pool + 0x1e4) = slot;
		*(char **)(pool + 0xd0) = *(char **)(pool + 0xcc) = pool;
		*(long *)(pool + 0x1e8) = 1;
	}
	else
	{
		*(char **)(pool + 0xcc) = 0;
		*(DWORD *)(pool + 0x1e0) = 0;
		*(char ***)(pool + 0x1e4) = 0;
	}
	if (g_00c7fe84)
		g_00c7fe84((CRITICAL_SECTION *)(pool + 0xa0), 4000);
	return 1;
}

extern char g_0088e800[];
int __fastcall fn_00732810(FARPROC proc);
int __stdcall fn_00733c90(int *report);
int __fastcall fn_00733d30(char *stack, int *report, int limit);
void fn_00733dd0();

// HYPOTHESIS: the first two words of the error record are its code
// and address. The finally handler at 0x00733c8a balances the nesting.
// FUNCTION: STARFLEETOP 0x00733b80
int __fastcall fn_00733b80(void *address, int error)
{
	int report[36];
	report[1] = (int)address;
	report[0] = error;
	if (!g_0088e800)
		return 0;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	typedef int (__stdcall *Handler)(int *);
	Handler &installed = *(Handler *)g_0088e800;
	Handler handler;
	if (installed)
	{
		if (fn_00732810((FARPROC)installed))
			handler = installed;
		else
			handler = installed = fn_00733c90;
	}
	else
		handler = 0;
	LeaveCriticalSection(&g_00c81980);
	if (!handler)
		return 0;
	int result;
	__try
	{
		if (fn_00733d30(g_0088e800, report, 0))
			result = 0;
		else
			result = (*handler)(report);
	}
	__finally
	{
		fn_00733dd0();
	}
	return result;
}

char *__fastcall fn_00733d10(unsigned int index);
int __fastcall fn_00735c10(const char *text, int retry, char *state, int *report);

// HYPOTHESIS: the first word of the report selects both the text and
// the available responses. The jump table maps 2 and 19 to retry.
// FUNCTION: STARFLEETOP 0x00733c90
int __stdcall fn_00733c90(int *report)
{
	int code = *report;
	if (!g_0088e800)
		return 0;
	int retry;
	switch (code)
	{
	case 2: case 19:
		retry = 1;
		break;
	case 3: case 4: case 5: case 6: case 7: case 8:
	case 9: case 10: case 11: case 12: case 13: case 14:
	case 16: case 17: case 18:
		retry = 0;
		break;
	default:
		retry = 0;
		code = 1;
	}
	char *text = fn_00733d10(code);
	return fn_00735c10(text, retry, g_0088e800, report);
}

// FUNCTION: STARFLEETOP 0x00733d10
char *__fastcall fn_00733d10(unsigned int index)
{
	if (index == 2)
		return g_007bbb84;
	return g_0088e474[index];
}

unsigned long *__fastcall fn_00735b90(char *stack, int create);

// HYPOTHESIS: report 2 allows one extra nested call to the handler.
// FUNCTION: STARFLEETOP 0x00733d30
int __fastcall fn_00733d30(char *stack, int *report, int limit)
{
	if (report && report[0] == 2)
		++limit;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	unsigned long *entry = fn_00735b90(stack, 1);
	if (!entry)
	{
		LeaveCriticalSection(&g_00c81980);
		fn_00735c10("\r\nMemory errors in too many threads concurrently.\n\r", 0, stack, 0);
		return 1;
	}
	int depth = entry[1]++;
	LeaveCriticalSection(&g_00c81980);
	if (depth == limit + 1)
		fn_00735c10("\r\nSmartHeap error handler recursively re-entered.\n\r", 0, stack, 0);
	return depth > limit;
}

void __fastcall fn_00735bf0(char *stack, unsigned long *result);

// HYPOTHESIS: the test is on the address of the shared state itself.
// FUNCTION: STARFLEETOP 0x00733dd0
void fn_00733dd0()
{
	if (g_0088e800 && fn_00733340(&g_00c81980, &g_00c7fe54))
	{
		unsigned long *entry = fn_00735b90(g_0088e800, 0);
		if (entry && --entry[1] == 0)
			fn_00735bf0(g_0088e800, entry);
		LeaveCriticalSection(&g_00c81980);
	}
}

extern char *g_0088e7b8;
char *fn_00733ea0(char *pool, char **list, unsigned long size, unsigned long flags, int extend);

// HYPOTHESIS: flags 0x01 and 0x10 select the root pool's list.
// FUNCTION: STARFLEETOP 0x00733e20
char *__fastcall fn_00733e20(char *pool, unsigned long size, unsigned long flags)
{
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	char **list;
	if (flags & 0x11)
	{
		if (!pool)
		{
			LeaveCriticalSection(&g_00c81980);
			fn_00733b80(0, 17);
			return 0;
		}
		pool = *(char **)(pool + 0xd0);
		list = (char **)(pool + 0x78);
	}
	else
	{
		pool = 0;
		list = &g_0088e7b8;
	}
	char *result = fn_00733ea0(pool, list, size, flags, 0);
	LeaveCriticalSection(&g_00c81980);
	return result;
}
