// Unit:      unsorted/fn_00733000.cpp
// Functions: 0x007330b0 to 0x00733ea0, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: this inline lock primitive returns the prior flag in EAX.
// VC6's imported API would emit an additional external call.

// X86-ASSEMBLY: a port to any other processor must replace this helper.
// Does: Takes a lock without waiting, in one step that no other processor can interrupt: if
//   *word is 1 (free) it becomes 0 (taken).
// In: word, the address of the lock.
// Out: the value *word had: 1 if the lock was taken just now, 0 if somebody else has it.
// Changes: eax, ecx, edx and the flags.
// Uses: x86.
// Replace with: an atomic compare-and-exchange of 1 for 0 that returns the old value
//   (InterlockedCompareExchange, or compare_exchange on a std::atomic). It must also keep
//   other reads and writes from moving across it, as the x86 one does.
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

// HYPOTHESIS: a record starts with its pool's address and links to the next one at +0x10; the
// records form a ring that g_00c7fe68 points into.
// FUNCTION: STARFLEETOP 0x00733170
char* __fastcall fn_00733170(char* pool)
{
	char* head = g_00c7fe68;
	char* record = head;
	if (record)
	{
		do
		{
			if (*(char **)record == pool)
				return record;
			record = *(char **)(record + 0x10);
		} while (record != head);
	}
	return 0;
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

void __fastcall fn_00733250(char *pool, char *name);

// HYPOTHESIS: creates the pool's named mutex, with a new random name while the name is taken.
// MATCH-ONLY: the cast of 0x00733170 is left from an earlier declaration without a parameter and
// changes nothing. With a break in place of the goto, the
// compiler saves esi only around the loop; the original saves it on entry.
// FUNCTION: STARFLEETOP 0x007331d0
int __fastcall fn_007331d0(char *pool, LPSECURITY_ATTRIBUTES security)
{
	typedef char *(__fastcall *Find)(char *);
	char *record = ((Find)fn_00733170)(pool);
	if (record)
	{
		if (!*(HANDLE *)(record + 0x0c))
		{
			fn_00733250(pool, pool + 0x5c);
			while (!(*(HANDLE *)(record + 0x0c) = CreateMutexA(security, FALSE, pool + 0x5c)))
			{
				if (GetLastError() != ERROR_ALREADY_EXISTS)
					goto check;
				fn_00733250(pool, pool + 0x5c);
			}
			return 1;
		}
	check:
		if (*(HANDLE *)(record + 0x0c))
			return 1;
	}
	return 0;
}

// HYPOTHESIS: the pool address is combined with the thread ID to seed the name.
// HYPOTHESIS: not exact. Only the stack cleanup differs: the original pops the
// argument of srand together with those of sprintf (add esp, 0x10 at the end),
// here it is popped before the first rand. Separate variables for the two
// numbers, comma expressions and an unprototyped rand all leave it there.
// FUNCTION: STARFLEETOP 0x00733250
void __fastcall fn_00733250(char *pool, char *name)
{
	srand(GetCurrentThreadId() ^ (unsigned int)pool);
	sprintf(name, "SHI%lX", (unsigned long)(rand() * rand()));
}

// FUNCTION: STARFLEETOP 0x00733290
void __fastcall fn_00733290(char *pool)
{
	typedef char *(__fastcall *Find)(char *);
	char *record = ((Find)fn_00733170)(pool);
	if (record)
		CloseHandle(*(HANDLE *)(record + 0x0c));
}

// FUNCTION: STARFLEETOP 0x007332b0
int __fastcall fn_007332b0(char *pool)
{
	typedef char *(__fastcall *Find)(char *);
	char *record = ((Find)fn_00733170)(pool);
	if (record)
		return WaitForSingleObject(*(HANDLE *)(record + 0x0c), INFINITE) != WAIT_FAILED;
	return 0;
}

// FUNCTION: STARFLEETOP 0x007332e0
void __fastcall fn_007332e0(char *pool)
{
	typedef char *(__fastcall *Find)(char *);
	char *record = ((Find)fn_00733170)(pool);
	if (record)
		ReleaseMutex(*(HANDLE *)(record + 0x0c));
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

// Gives up the rest of the time slice. Its 14 callers are all in the allocator (0x0072f1c0 to
// 0x00735750) and pass nothing.
// FUNCTION: STARFLEETOP 0x00733550
void fn_00733550()
{
	Sleep(0);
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

// X86-ASSEMBLY: a port to any other processor must replace this helper.
// Does: Changes *slot from expected to value, in one step that no other processor can
//   interrupt; if *slot is not expected it stays as it is.
// In: slot, the address; value, the new content; expected, the content it must have.
// Out: the content *slot had: equal to expected if the change was made.
// Changes: eax, ecx, edx and the flags.
// Uses: x86.
// Replace with: an atomic compare-and-exchange of a pointer that returns the old value
//   (InterlockedCompareExchangePointer, or compare_exchange on a std::atomic). It must also
//   keep other reads and writes from moving across it, as the x86 one does.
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
	void **item = (void **)block;
	if (!g_00c7fe7c)
	{
		void **busy = (void **)(pool + 0xc0);
		if ((!*(void *volatile *)busy || !poolTakeToken(busy)) &&
		    (!*(DWORD *)(pool + 0xc4) || *(DWORD *)(pool + 0xc4) != GetCurrentThreadId()))
		{
			void **head = (void **)(pool + 0xc8);
			void *old;
			do
			{
				old = *head;
				*item = old;
			} while (poolCompareExchange(head, item, old) != old);
			return 1;
		}
	}
	return 0;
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

extern CRITICAL_SECTION g_00c819a0;
extern int g_00c7fe80;
extern unsigned long g_0088e330[67];
char *fn_00735190(char *pool);

static __forceinline int TryPool(char *pool)
{
	if (g_00c7fe7c)
		return 1;
	void **busy = (void **)(pool + 0xc0);
	return *(void *volatile *)busy && poolTakeToken(busy);
}

static __forceinline void ReleaseSharedSlot(char **slot)
{
	--*(long *)(*slot + 0x1f4);
	--g_00c7fe80;
	*slot = 0;
}

// HYPOTHESIS: pick a subpool for a thread, sharing the least-assigned
// pool when at capacity. Borrow another slot on contention or raise
// the capacity to the next value in the table at 0x0088e330.
// FUNCTION: STARFLEETOP 0x00733660
char *fn_00733660(char *pool)
{
	if (g_00c7fe7c)
		return pool;
	char *root = *(char **)(pool + 0xd0);
	char **slots = (char **)(root + 0xd4);
	int &count = *(int *)(root + 0x1e8);
	int &capacity = *(int *)(root + 0x1ec);
	for (;;)
	{
		char **slot = slots + GetCurrentThreadId() % 67;
		char *candidate = *slot;
		if (candidate)
		{
			if (TryPool(candidate))
				return candidate;
		}
		else
		{
	assign:
			EnterCriticalSection(&g_00c819a0);
			if (!*slot)
			{
				if (count >= capacity)
				{
					char *p = root;
					char *best = root;
					do
					{
						if (*(long *)(p + 0x1f4) < *(long *)(best + 0x1f4))
							best = p;
						p = *(char **)(p + 0xcc);
					} while (p != root);
					++*(long *)(best + 0x1f4);
					++g_00c7fe80;
					*slot = best;
				}
				else
				{
					candidate = fn_00735190(root);
					if (candidate)
					{
						++count;
						*(long *)(candidate + 0x1f4) = 0;
						*(char **)(candidate + 0xd0) = root;
						*slot = candidate;
						if (slot == slots + GetCurrentThreadId() % 67)
						{
							*(DWORD *)(candidate + 0x1e0) = GetCurrentThreadId();
							*(char ***)(candidate + 0x1e4) = slot;
						}
						else
							*(DWORD *)(candidate + 0x1e0) = 0;
						*(char **)(candidate + 0xcc) = *(char **)(root + 0xcc);
						*(char **)(root + 0xcc) = candidate;
						*(unsigned short *)(candidate + 0x2c) = *(unsigned short *)(root + 0x2c);
						*(unsigned short *)(candidate + 0x2e) = *(unsigned short *)(root + 0x2e);
						*(unsigned short *)(candidate + 0x30) = *(unsigned short *)(root + 0x30);
						*(unsigned short *)(candidate + 0x32) = *(unsigned short *)(root + 0x32);
						*(unsigned long *)(candidate + 0x38) = *(unsigned long *)(root + 0x38);
						*(unsigned long *)(candidate + 0x3c) = *(unsigned long *)(root + 0x3c);
						*(unsigned long *)(candidate + 0x38) = *(unsigned long *)(root + 0x38);
						*(unsigned long *)(candidate + 0x40) = *(unsigned long *)(root + 0x40);
						*(unsigned long *)(candidate + 0x44) = *(unsigned long *)(root + 0x44);
					}
				}
			}
			LeaveCriticalSection(&g_00c819a0);
			candidate = *slot;
			if (candidate && TryPool(candidate))
				return candidate;
		}
		char *first = *slot ? *(char **)(*slot + 0xcc) : root;
		candidate = first;
		do
		{
			if (TryPool(candidate))
				return candidate;
			candidate = *(char **)(candidate + 0xcc);
		} while (candidate != first);
		if (count < capacity)
		{
			EnterCriticalSection(&g_00c819a0);
			if (count < capacity)
			{
				if (*slot && *(long *)(*slot + 0x1f4) && *(char ***)(*slot + 0x1e4) != slot)
					ReleaseSharedSlot(slot);
				else
				{
					slot = (char **)(root + 0xd0);
					if (g_00c7fe80)
					{
						int remaining = 67;
						while (remaining--)
						{
							++slot;
							if (*slot && *(long *)(*slot + 0x1f4) && *(char ***)(*slot + 0x1e4) != slot)
							{
								ReleaseSharedSlot(slot);
								break;
							}
						}
					}
					else
					{
						int remaining = 67;
						while (remaining--)
						{
							if (!*++slot)
								break;
						}
					}
				}
			}
			LeaveCriticalSection(&g_00c819a0);
			if (!*slot)
				goto assign;
		}
		if (*slot && capacity < *(int *)(root + 0x1f0) && count >= capacity)
		{
			EnterCriticalSection(&g_00c819a0);
			if (count >= capacity)
			{
				capacity = g_0088e330[capacity];
				if (*(long *)(*slot + 0x1f4) && *(char ***)(*slot + 0x1e4) != slot)
					ReleaseSharedSlot(slot);
			}
			LeaveCriticalSection(&g_00c819a0);
		}
		else
			fn_00733550();
	}
}

extern int g_0088e440;
extern char g_0088e444[];
extern char g_0088e460[];
extern int g_00c7fe78;
extern DWORD (WINAPI *g_00c7fe84)(LPCRITICAL_SECTION section, DWORD count);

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
// and address. All 266 bytes up to 0x00733c8a agree; what differs is only that the finally
// handler (call 0x00733dd0, ret) is a separate function row at 0x00733c8a in the original's index.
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

#include <string.h>

extern unsigned long g_00c7fe98;
extern unsigned long g_00c7fe8c;
extern unsigned long g_00c7fe90;
extern unsigned long g_0088e7dc;
extern unsigned long g_0088e7e0;
extern char g_0088e7e8[];
unsigned long fn_00732710();
char *fn_007323b0(char *pool, char *start, unsigned long size, unsigned long *actual, unsigned long flags);
void __fastcall fn_00734940(char *pool, char *node);
char *fn_00734a20(char *pool, char *start, char *previous, unsigned long size, unsigned long flags);
int fn_00734d70(char *pool, char *region, unsigned long size, int track);
int fn_00734e10(char *region, unsigned long oldSize, unsigned long newSize, int track);

// HYPOTHESIS: an inline search for a free reservation that is large enough and whose first need
// bytes are, or can be, committed. The entry at 0x0088e7e8 stands for "none on the list".
static inline char *FindRegionEntry(char **list, unsigned long need)
{
	char *node = g_0088e7e8;
	char *head = *list;
	char *entry = head;
	for (;;)
	{
		do
		{
			if (*(unsigned long *)(entry + 0xc) >= need)
			{
				node = entry;
				break;
			}
			entry = *(char **)(entry + 4);
		} while (entry != head);
		char *base = *(char **)node;
		if (!base)
			return 0;
		if (*(unsigned long *)(base + 8) >= need ||
		    fn_00734e10(base, *(unsigned long *)(base + 8), need, 1))
			break;
		entry = *(char **)(node + 4);
		node = g_0088e7e8;
		head = *list;
		if (entry == head)
		{
			node = 0;
			break;
		}
	}
	return node;
}

// HYPOTHESIS: two sizes are maintained, page-rounded committed bytes
// and a 64K-rounded reservation. The low bit tags a size, not a node.
// HYPOTHESIS: not exact. The search ends in xor edi,edi where the original jumps to the call of
// 0x00734a20. The old committed size sits in edx here; the original keeps it only on the stack until
// 0x00733ff0, then in ecx, and holds a zero in edx up to the test of the region at 0x0073407f. The
// scratch registers after that follow from it.
// FUNCTION: STARFLEETOP 0x00733ea0
char *fn_00733ea0(char *pool, char **list, unsigned long size, unsigned long flags, int extend)
{
	char *region = 0;
	unsigned long request = size;
	if ((flags & 0x1000) && request > 0xfff0)
		request = 0xfff0;
	request += 16;
	unsigned long need = (request + (g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) - 1) &
	                     ~((g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) - 1);
	size = need;
	unsigned long span = (need + 0xffff) & 0xffff0000;
	if (need < g_0088e7e0 || extend || pool)
	{
		char *node = FindRegionEntry(list, need);
		if (!node)
			node = fn_00734a20(pool, 0, 0, span, flags & ~0x2100UL);
		if (node)
		{
			region = *(char **)node;
			unsigned long committed = *(unsigned long *)(region + 8);
			*(char **)region = 0;
			*(unsigned long *)region = span | 1;
			unsigned long old = committed;
			if (committed >= span)
				committed = span;
			*(unsigned long *)(region + 8) = committed;
			if (!*(char **)(region + 4))
			{
				char *end = region + *(unsigned long *)(node + 0xc);
				if (end)
					*(unsigned long *)(end + 0xc) = *(unsigned long *)(node + 0xc) - span;
			}
			if (*(unsigned long *)(region + 8) > need && !fn_00734d70(pool, region, need, 1))
				size = *(unsigned long *)(region + 8);
			char *tail = region + span;
			if (*(unsigned long *)(node + 0xc) > span &&
			    (old > span || fn_00734e10(tail, 0, g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710()), 1)))
			{
				*(char **)node = tail;
				*(unsigned long *)(node + 0xc) -= span;
				if (*(char **)(region + 4))
				{
					*(char **)(tail + 4) = *(char **)(region + 4);
					*(char **)(region + 4) = 0;
					**(char ***)(tail + 4) = tail;
				}
				else
					*(char **)(tail + 4) = 0;
				*(char **)tail = node;
				if (old > span)
					*(unsigned long *)(tail + 8) = old - span;
				*(long *)(tail + 0xc) = 0;
			}
			else
			{
				*(char **)region = 0;
				*(unsigned long *)region = *(unsigned long *)(node + 0xc) | 1;
				fn_00734940(pool, node);
			}
			g_00c7fe90 -= *(unsigned long *)(region + 8);
			need = size;
		}
		if (!region && pool)
			goto done;
	}
	if (!region)
	{
		size = span;
		if (!(flags & 0x80) && g_00c7fe8c + span > g_0088e7dc && !fn_00733b80(0, 19))
			return 0;
		region = fn_007323b0(0, 0, span, &size, flags | 0x2000);
		if (!region)
			goto done;
		*(char **)region = 0;
		*(unsigned long *)region = size | 1;
		*(char **)(region + 4) = 0;
		*(unsigned long *)(region + 8) = size;
		*(long *)(region + 0xc) = 16;
		g_00c7fe8c += size;
	}
	region += 16;
	if (flags & 0x100)
		memset(region, 0, need - 16);
done:
	return region;
}
