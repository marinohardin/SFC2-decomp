// Unit:      unsorted/fn_00735000.cpp
// Functions: 0x00735170 to 0x00735c10, 12 in op/UNITS.tsv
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

extern int g_00c7fe54;
extern CRITICAL_SECTION g_00c81980;
extern char g_0088e800[];
extern char *g_0088e804;
char *__fastcall fn_00732830(char *pool, const char *name, int param_3, int *existed);
int __fastcall fn_00735900(char *pool);
int fn_00733340(CRITICAL_SECTION *section, int *initialized);
char *fn_00732f70();

// HYPOTHESIS: attaches to a shared pool and links a newly attached one into the shared state's list.
// MATCH-ONLY: the claimed declarations of 0x00735900 and 0x00732f70 lack the register arguments
// this caller sets (a zero in edx, the pool in ecx), so the calls cast them.
// FUNCTION: STARFLEETOP 0x007351c0
char *fn_007351c0(char *pool, const char *name)
{
	typedef int (__fastcall *Release)(char *, int);
	typedef char *(__fastcall *Link)(char *);
	int existed = 0;
	pool = fn_00732830(pool, name, 0, &existed);
	if (pool && !existed)
	{
		if (!g_0088e800)
		{
			((Release)fn_00735900)(pool, 0);
			pool = 0;
		}
		else
		{
			if (!fn_00733340(&g_00c81980, &g_00c7fe54))
				return 0;
			*((pool[0x2a] & 1) ? (char **)((Link)fn_00732f70)(pool) : (char **)(pool + 0x58)) = g_0088e804;
			g_0088e804 = pool;
			LeaveCriticalSection(&g_00c81980);
		}
	}
	return pool;
}

extern unsigned long g_00c7fe98;
unsigned long fn_00732710();
int fn_00733370();
void fn_00733400();
char *__fastcall fn_00732ad0(unsigned long initial, unsigned long size, unsigned long flags,
	char *address, unsigned long count, DWORD *ids, LPSECURITY_ATTRIBUTES security, const char *name);
char *__fastcall fn_00734fa0(unsigned long size, unsigned long available, unsigned long flags,
	char *address, LPSECURITY_ATTRIBUTES security);
char *__fastcall fn_00733e20(char *pool, unsigned long size, unsigned long flags);
int __fastcall fn_00733b80(void *address, int error);
int __fastcall fn_007331d0(char *pool, LPSECURITY_ATTRIBUTES security);
int __fastcall fn_00734160(char *pool, void *memory);
int fn_00733a00(char *pool);
unsigned long __fastcall fn_00734810(void *memory);
int __stdcall fn_00735750(char *pool, unsigned short size);
unsigned long __stdcall fn_0072f3d0(char *pool, unsigned long requested, int type);

// HYPOTHESIS: the names of these helpers. The system page size is read again at every use.
#define POOL_PAGE_SIZE() (g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710()))
#define POOL_FIRST_SIZE() (POOL_PAGE_SIZE() - 16 < 0x800 ? 0x800 : POOL_PAGE_SIZE() - 16)

// HYPOTHESIS: creates a pool: a named one is attached to when it exists, one with an address is
// built there, any other is allocated. The third argument is the size of the caller's memory.
// MATCH-ONLY: the casts of 0x00735900 and 0x00732f70 are the ones 0x007351c0 needs.
// FUNCTION: STARFLEETOP 0x00735250
char *__fastcall fn_00735250(unsigned long blockSize, unsigned long blocks, unsigned long size, unsigned long flags,
	char *address, unsigned long count, unsigned long ids, unsigned long security, unsigned long name)
{
	typedef int (__fastcall *Release)(char *, int);
	typedef char *(__fastcall *Link)(char *);
	char *pool;
	if (!g_0088e800)
		return 0;
	if (!fn_00733370())
		return 0;
	for (;;)
	{
		if (name)
		{
			pool = fn_007351c0(0, (const char *)name);
			if (pool)
				goto done;
			pool = fn_00732ad0(POOL_FIRST_SIZE(), size, flags | 0x1100, address, count, (DWORD *)ids,
				(LPSECURITY_ATTRIBUTES)security, (const char *)name);
		}
		else if (address)
			pool = fn_00734fa0(POOL_FIRST_SIZE(), size, flags | 0x1100, address, (LPSECURITY_ATTRIBUTES)security);
		else
			pool = fn_00733e20(0, POOL_FIRST_SIZE(), (flags & ~4) | 0x1100);
		if (pool)
			break;
		if (!fn_00733b80(0, 2))
			goto done;
	}
	{
		for (int i = 0; i < 7; ++i)
			((char **)pool)[i] = 0;
	}
	*(char **)(pool + 0x1c) = 0;
	*(char **)(pool + 0x20) = 0;
	*(char **)(pool + 0x24) = 0;
	*(unsigned short *)(pool + 0x28) = 0xbead;
	*(unsigned short *)(pool + 0x2a) = (unsigned short)(flags & 0xfffd);
	*(unsigned short *)(pool + 0x2c) = 0;
	*(unsigned short *)(pool + 0x2e) = 0x100;
	*(unsigned long *)(pool + 0x54) = 2;
	if (!*(unsigned short *)(pool + 0x30))
	{
		*(unsigned short *)(pool + 0x30) = 0xfff0;
		*(unsigned short *)(pool + 0x32) = 0xfff0 >> 2;
	}
	*(unsigned long *)(pool + 0x38) = 0;
	*(unsigned long *)(pool + 0x3c) = 0xfffffffe;
	*(unsigned long *)(pool + 0x40) = 0;
	*(unsigned long *)(pool + 0x44) = 0x100000;
	*(unsigned long *)(pool + 0x48) = 0;
	*(unsigned long *)(pool + 0x4c) = 0;
	*(unsigned long *)(pool + 0x50) = 0;
	*(char **)(pool + 0x5f0) = 0;
	*(char **)(pool + 0x5e8) = 0;
	if ((flags & 1) && !(flags & 0x10))
		flags |= 2;
	if (flags & 0x8000)
		flags |= 2;
	if (flags & 2)
	{
		*(long *)(pool + 0xb8) = 0;
		*(long *)(pool + 0xbc) = 0;
		if ((pool[0x2a] & 1) ? fn_007331d0(pool, 0) :
		    (InitializeCriticalSection((CRITICAL_SECTION *)(pool + 0xa0)), 1))
			*(unsigned short *)(pool + 0x2a) = (unsigned short)flags;
		else
		{
			fn_00734160(pool, pool);
			pool = 0;
			goto done;
		}
	}
	if ((flags & 0x11) && !fn_00732830(pool, (const char *)name, 1, 0))
	{
		pool = 0;
		goto done;
	}
	fn_00733a00(pool);
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	if (!(flags & 1))
		*(char **)(pool + 0x5c) = g_0088e800;
	*((pool[0x2a] & 1) ? (char **)((Link)fn_00732f70)(pool) : (char **)(pool + 0x58)) = g_0088e804;
	g_0088e804 = pool;
	LeaveCriticalSection(&g_00c81980);
	*(unsigned long *)(pool + 0x34) = fn_00734810(pool);
	if (!fn_00735750(pool, (unsigned short)blockSize))
	{
		((Release)fn_00735900)(pool, 0);
		pool = 0;
		goto done;
	}
	if (blocks)
		fn_0072f3d0(pool, *(unsigned short *)(pool + 0x2c) * blocks, 1);
done:
	fn_00733400();
	return pool;
}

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

extern int g_00c7fe54;
extern CRITICAL_SECTION g_00c81980;
extern char *g_00c7fe6c;
extern char *g_00c7fe9c;
int fn_00733430(char *pool);
int fn_00733340(CRITICAL_SECTION *section, int *initialized);
void __fastcall fn_00735af0(char *pool);
int __fastcall fn_00734150(void *memory);
void __fastcall fn_00733290(char *pool);
int __fastcall fn_00732a40(char *pool, int mode);
void fn_00733500();

// HYPOTHESIS: shared pools have a separate release path. For ordinary
// pools, clear tags before releasing the regions, slabs and the pool.
// FUNCTION: STARFLEETOP 0x00735900
int __fastcall fn_00735900(char *pool)
{
	int clear = 1;
	int status = fn_00733430(pool);
	if (status == -1)
		goto success;
	if (!status)
		goto failure;
again:
	{
		char *first = *(char **)(pool + 0xd0);
		if (first)
			pool = first;
		else
			first = pool;
		if (pool[0x2a] & 0x11)
		{
			for (char *p = *(char **)(first + 0xcc); p != first; p = *(char **)(p + 0xcc))
				fn_00735af0(p);
		}
		do
		{
			char *next = *(char **)(pool + 0xcc);
			g_00c7fe9c = pool;
			if (!fn_00733340(&g_00c81980, &g_00c7fe54))
				goto failure;
			if (pool[0x2a] & 0x11)
			{
				clear = !fn_00732a40(pool, 0);
				g_00c7fe9c = 0;
				LeaveCriticalSection(&g_00c81980);
				break;
			}
			fn_00735af0(pool);
			if (clear)
				*(unsigned short *)(pool + 0x28) = 0;
			for (int i = 0; i < 7; ++i)
			{
				char *entry = ((char **)pool)[i];
				if (!entry)
					continue;
				do
				{
					if (clear)
						*(unsigned short *)(*(char **)(entry + 4) + 0xa) = 0;
					fn_00734150(*(char **)(entry + 4));
					entry = *(char **)(entry + 8);
				} while (entry != ((char **)pool)[i]);
			}
			char *item = *(char **)(pool + 0x5e8);
			while (item)
			{
				char *link = *(char **)item;
				fn_00734150(item);
				item = link;
			}
			item = *(char **)(pool + 0x24);
			while (item)
			{
				char *link = *(char **)item;
				fn_00734150(item);
				item = link;
			}
			unsigned short mode = *(unsigned short *)(pool + 0x2a);
			if (mode & 2)
			{
				if (mode & 1)
					fn_00733290(pool);
				else
					DeleteCriticalSection((CRITICAL_SECTION *)(pool + 0xa0));
			}
			g_00c7fe9c = 0;
			LeaveCriticalSection(&g_00c81980);
			fn_00734150(pool);
			pool = next;
		} while (pool != first);
	}
	if (g_00c7fe6c)
	{
		if (fn_00733340(&g_00c81980, &g_00c7fe54))
		{
			pool = g_00c7fe6c;
			g_00c7fe6c = *(char **)(pool + 0x1f8);
			LeaveCriticalSection(&g_00c81980);
			goto again;
		}
failure:
		return 0;
	}
	fn_00733500();
success:
	return 1;
}

void fn_00732f80();

// HYPOTHESIS: unlinks a pool from its state's list. The link of a shared pool is in this
// process's own record of it, which is released with the link.
// MATCH-ONLY: 0x00732f70 and 0x00732f80 are declared without the pool this caller passes in ecx,
// so the calls cast them.
// FUNCTION: STARFLEETOP 0x00735af0
void __fastcall fn_00735af0(char *pool)
{
	typedef char *(__fastcall *Link)(char *);
	typedef void (__fastcall *Unlink)(char *);
	char *previous = 0;
	char *state = (pool[0x2a] & 1) ? g_0088e800 : *(char **)(pool + 0x5c);
	char *current = *(char **)(state + 4);
	while (current)
	{
		if (current == pool)
		{
			if (previous)
				*((previous[0x2a] & 1) ? (char **)((Link)fn_00732f70)(previous) : (char **)(previous + 0x58)) =
					*((current[0x2a] & 1) ? (char **)((Link)fn_00732f70)(current) : (char **)(current + 0x58));
			else
				*(char **)(state + 4) =
					*((current[0x2a] & 1) ? (char **)((Link)fn_00732f70)(current) : (char **)(current + 0x58));
			if (pool[0x2a] & 1)
				((Unlink)fn_00732f80)(pool);
			break;
		}
		previous = current;
		current = *((current[0x2a] & 1) ? (char **)((Link)fn_00732f70)(current) : (char **)(current + 0x58));
	}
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
