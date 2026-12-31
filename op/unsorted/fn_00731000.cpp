// Unit:      unsorted/fn_00731000.cpp
// Functions: 0x007310b0 to 0x00731fe0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: this inline lock primitive returns the prior flag in EAX.
// VC6's imported API would emit an additional external call.

// X86-ASSEMBLY: a port to any other processor must replace this helper.
// Does: Takes a lock without waiting, in one step that no other processor can interrupt: if
//   *slot is 1 (free) it becomes 0 (taken).
// In: slot, the address of the lock.
// Out: the value *slot had: 1 if the lock was taken just now, 0 if somebody else has it.
// Changes: eax, ecx, edx and the flags.
// Uses: x86.
// Replace with: an atomic compare-and-exchange of 1 for 0 that returns the old value
//   (InterlockedCompareExchange, or compare_exchange on a std::atomic). It must also keep
//   other reads and writes from moving across it, as the x86 one does.
static inline int poolTakeToken(void **slot)
{
	__asm
	{
		mov ecx, slot
		mov eax, 1
		xor edx, edx
		lock cmpxchg [ecx], edx
	}
}

int __fastcall fn_00732060(char *region);
int __fastcall fn_00732110(char *region);

// HYPOTHESIS: a free block links to the next and previous free blocks
// at offsets 2 and 6. The word before its successor repeats its size.
static __forceinline void UnlinkAdjacent(char **first, char *block)
{
	if (block == *first)
		*first = *(char **)(block + 2);
	*(char **)(*(char **)(block + 6) + 2) = *(char **)(block + 2);
	*(char **)(*(char **)(block + 2) + 6) = *(char **)(block + 6);
}

// HYPOTHESIS: resize in place, splitting off a free tail if it
// meets the page's minimum or the tagged-block minimum of 16.
// HYPOTHESIS: not exact. The blocks are in the original's order, but page
// takes ebx here. The original spills page when growing, reloads it in edx for
// the split, and keeps the next block's size in ebx.
// FUNCTION: STARFLEETOP 0x007310b0
int __fastcall fn_007310b0(char *block, unsigned long size)
{
	unsigned short old = *(unsigned short *)block & 0x7ffc;
	unsigned short need = (unsigned short)((size + 9) & 0xfff8);
	unsigned short left;
	char *next;
	char *page;
	char *base;
	char *head;
	int least;
	if (need <= 16)
		need = 16;
	if (need <= old)
	{
		least = (*(unsigned short *)block & 0x8000) ? 16 : *(unsigned short *)(((unsigned long)block & 0xffff0000) + 0x24);
		left = old - need;
		if (left >= least)
		{
			next = block + old;
			if (!(*(unsigned short *)next & 1))
			{
				left += *(unsigned short *)next & 0xfffc;
				UnlinkAdjacent((char **)(((unsigned long)block & 0xffff0000) + 0x1c), next);
			}
			page = (char *)((unsigned long)block & 0xffff0000);
			if (left > **(unsigned short **)(page + 0x14))
				**(unsigned short **)(page + 0x14) = left;
			goto split;
		}
	}
	else
	{
		next = block + old;
		if ((*(unsigned short *)next & 1) || need > old + (*(unsigned short *)next & 0xfffc))
			return 0;
		base = (char *)((unsigned long)block & 0xffff0000);
		page = base;
		UnlinkAdjacent((char **)(base + 0x1c), next);
		least = (*(unsigned short *)block & 0x8000) ? 16 : *(unsigned short *)(base + 0x24);
		left = (*(unsigned short *)next & 0xfffc) - need + old;
		if (left >= least)
		{
		split:
			*(unsigned short *)block = (*(unsigned short *)block & 0x8003) | need;
			block += need;
			*(unsigned short *)block = left | 2;
			head = *(char **)(page + 0x20);
			*(char **)(block + 6) = head;
			*(char **)(block + 2) = *(char **)(head + 2);
			*(char **)(*(char **)(head + 2) + 6) = block;
			*(char **)(head + 2) = block;
			block += left;
			*(unsigned short *)block &= 0xfffd;
			*(unsigned short *)(block - 2) = left;
		}
		else
		{
			*(unsigned short *)block += *(unsigned short *)next & 0xfffc;
			next += *(unsigned short *)next & 0xfffc;
			*(unsigned short *)next |= 2;
		}
	}
	return 1;
}

unsigned long __fastcall fn_00734810(void *memory);

// HYPOTHESIS: the lower three bits of the page tag select one of six
// representations of the size of the allocation.
// FUNCTION: STARFLEETOP 0x00731270
unsigned long fn_00731270(void *memory)
{
	char *block = (char *)memory;
	char *page = (char *)((unsigned long)memory & 0xffff0000);
	unsigned long size;
	switch (page[0x1a] & 7)
	{
	case 4:
		size = (unsigned char)block[-1] * 8 + 7;
		break;
	case 5:
		size = *(unsigned long *)(page + 0x30) * 4;
		break;
	case 0:
	case 2:
		{
			unsigned short tag = *(unsigned short *)(block - 2);
			size = (tag & 0x7ffc) - 2;
			if (tag & 0x8000)
				size -= 6;
			break;
		}
	case 1:
		size = *(unsigned short *)(*(char **)(page + 0x10) + 0x2c);
		break;
	case 3:
		{
			char *region = page + 0x10;
			size = fn_00734810(region) - 0x28;
			if (*(unsigned long *)(region + 0x10))
				size -= *(unsigned long *)(region + 0x10);
			break;
		}
	default:
		size = (unsigned long)-1;
		break;
	}
	return size;
}

int __fastcall fn_00733b80(void *address, int error);

// FUNCTION: STARFLEETOP 0x00731300
unsigned long __stdcall fn_00731300(void *memory)
{
	char *page = (char *)((unsigned long)memory & 0xffff0000);
	if ((*(unsigned short *)(page + 0x1a) & 0xfff8) != 0xcad0)
	{
		fn_00733b80(memory, 14);
		return (unsigned long)-1;
	}
	return fn_00731270(memory);
}

// HYPOTHESIS: the two getters at 0x0073b008 and 0x0073b002 return
// a mode flag and the allocation failure handler, respectively.
typedef int (*fn_00731340_handler)(unsigned int);
int fn_0073b008();
fn_00731340_handler fn_0073b002();

// FUNCTION: STARFLEETOP 0x00731340
int fn_00731340(unsigned int size, int checkMode)
{
	if (!checkMode || fn_0073b008())
	{
		fn_00731340_handler handler = fn_0073b002();
		if (handler && handler(size))
			return 1;
	}
	return 0;
}

extern char *g_00c7fe34;
extern unsigned long g_0088e2b8;
extern int g_0088e20c;
extern unsigned long g_00c7fea0;
extern unsigned short g_0088e7f8;
int fn_00733300();
void fn_00733320();
char *__stdcall fn_00735170(unsigned long flags);
unsigned long __stdcall fn_00735590(char *pool, unsigned long size);
int __stdcall fn_00735750(char *pool, unsigned short size);
void LogThreadEvent(char *, long);
typedef void (*fn_00731380_hook)();

// HYPOTHESIS: the two optional sizes configure the default pool.
// FUNCTION: STARFLEETOP 0x00731380
char *fn_00731380()
{
	if (!fn_00733300())
		return 0;
	if (!g_00c7fe34)
	{
		// MATCH-ONLY: the no-argument hook shares 0x006c9980 with LogThreadEvent.
		((fn_00731380_hook)LogThreadEvent)();
		g_0088e20c = 1;
		g_00c7fe34 = fn_00735170(g_0088e2b8);
		if (g_00c7fe34)
		{
			if (g_00c7fea0)
				fn_00735590(g_00c7fe34, g_00c7fea0);
			if (g_0088e7f8 != 0xffff)
				fn_00735750(g_00c7fe34, g_0088e7f8);
		}
	}
	fn_00733320();
	return g_00c7fe34;
}

// HYPOTHESIS: +0xd0 identifies the first pool, +0xcc the next pool.
// FUNCTION: STARFLEETOP 0x007313f0
unsigned long __stdcall fn_007313f0(char *pool)
{
	unsigned long total = 0;
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return (unsigned long)-1;
	}
	if (*(char **)(pool + 0xd0))
		pool = *(char **)(pool + 0xd0);
	do
	{
		total += *(unsigned long *)(pool + 0x34);
		pool = *(char **)(pool + 0xcc);
	} while (pool && pool != *(char **)(pool + 0xd0));
	return total;
}

#include <windows.h>

extern int g_00c7fe7c;
void fn_00733550();    // HYPOTHESIS: folded no-argument yield, Sleep(0).
void fn_00733610(char *pool);
int __fastcall fn_007332b0(char *pool);
void __fastcall fn_007332e0(char *pool);
int __fastcall fn_007315d0(char *pool, char **state, int mode, int resume);

// HYPOTHESIS: preserve the requested pool in state[1] and resume
// from the current pool in state[8] when walking a linked set.
// FUNCTION: STARFLEETOP 0x00731450
int __stdcall fn_00731450(char *pool, char **state)
{
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return -2;
	}
	if (!state[0])
		state[1] = pool;
	if (*(char **)(pool + 0xd0))
		pool = state[0] ? state[8] : *(char **)(pool + 0xd0);
	for (;;)
	{
		unsigned short lockFlags = *(unsigned short *)(pool + 0x2a);
		if (lockFlags & 2)
		{
			if (lockFlags & 1)
			{
				if (!fn_007332b0(pool))
					return -2;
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
						if (*(void **)(pool + 0xc0) && poolTakeToken((void **)(pool + 0xc0)))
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
		int result = fn_007315d0(pool, state, 1, 0);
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
		if (result || *(char **)(pool + 0xcc) == *(char **)(pool + 0xd0))
			return result;
		pool = *(char **)(pool + 0xcc);
		state[0] = 0;
	}
}

int __fastcall fn_00731750(char *page, char **state);
int __fastcall fn_00731800(char *region, char **state, int check);
int __fastcall fn_00731900(char *region, char **state, int check);
int __fastcall fn_00731a50(char *region, char **state);
int __fastcall fn_00731b90(char *region, char **state, int check);

// HYPOTHESIS: state[7] saves the region list cursor. Bits 12..14
// in its second word recover the list index when resuming a walk.
// FUNCTION: STARFLEETOP 0x007315d0
int __fastcall fn_007315d0(char *pool, char **state, int mode, int resume)
{
	char *entry;
	unsigned short kind;
	if (!state[0] && !resume)
	{
		entry = *(char **)pool;
		kind = 0;
		state[8] = pool;
	}
	else
	{
		entry = state[7];
		kind = (*(unsigned short *)(entry + 2) >> 12) & 7;
	}
	int result = mode;
	for (;;)
	{
		while (!entry)
		{
			if (++kind == 7)
				return 0;
			entry = ((char **)pool)[kind];
		}
		char *region = *(char **)(entry + 4);
		switch (kind)
		{
		case 4:
			result = fn_00731800(region, state, mode);
			break;
		case 5:
			result = fn_00731900(region, state, mode);
			break;
		case 0:
		case 2:
			result = fn_00731a50(region, state);
			mode = 1;
			break;
		case 1:
			result = fn_00731b90(region, state, mode);
			break;
		case 3:
			result = fn_00731750(region, state);
			mode = 1;
			break;
		case 6:
			if (state[0])
				result = 0;
			else
			{
				state[0] = region;
				*(long *)(state + 2) = 16;
				*(long *)(state + 4) = fn_00734810(region);
				state[3] = 0;
				state[5] = 0;
				state[6] = 0;
				result = 1;
			}
			break;
		default:
			break;
		}
		if (result)
		{
			if (result == -2)
				fn_00733b80(*(void **)region, 11);
			state[7] = entry;
			return result;
		}
		state[0] = 0;
		entry = *(char **)(entry + 8);
		if (entry == ((char **)pool)[kind])
			entry = 0;
	}
}

// HYPOTHESIS: this iterator visits the one allocation in a type 3 page.
// Its entry holds the address, size, descriptor and descriptor's byte at +6.
// FUNCTION: STARFLEETOP 0x00731750
int __fastcall fn_00731750(char *page, char **state)
{
	if (state[0])
		return 0;
	state[0] = page + 0x28;
	unsigned long &size = *(unsigned long *)(state + 4);
	unsigned long remaining = fn_00734810(page) - 0x28;
	size = remaining;
	if (*(unsigned long *)(page + 0x10))
	{
		state[0] += *(unsigned long *)(page + 0x10);
		size = remaining - *(unsigned long *)(page + 0x10);
	}
	state[5] = *(char **)(page + 0x0c);
	if (state[5] && *(char **)state[5] != state[0])
		return -2;
	char *descriptor = *(char **)(page + 0x0c);
	*(unsigned long *)(state + 6) = descriptor ? (unsigned char)descriptor[6] : 0;
	*(int *)(state + 3) = 1;
	switch ((unsigned char)page[0x14])
	{
	case 0:
		*(int *)(state + 2) = 4;
		break;
	case 2:
		*(int *)(state + 2) = 2;
		break;
	default:
		return -2;
	}
	return 1;
}

int __fastcall fn_00732740(char *start, unsigned long size, unsigned long flags);
int __fastcall fn_00731a00(char *pool, char *block);

// HYPOTHESIS: state[0] is the iterator, state[8] the owning pool.
// A final free span starts at the frontier held at region + 0x14.
// FUNCTION: STARFLEETOP 0x00731800
int __fastcall fn_00731800(char *region, char **state, int check)
{
	char *block;
	char *&end = *(char **)(region + 0x10);
	char *&frontier = *(char **)(region + 0x14);
	if (state[0])
	{
		if (state[0] == frontier)
			block = end;
		else
		{
			block = state[0] + (unsigned char)state[0][-1] * 8 + 8;
			if ((block != end && block < region + 0x28) || block > frontier)
				return -2;
		}
	}
	else
	{
		unsigned long extent = (unsigned short)(end - region - 1);
		if (extent > 0xffff || !fn_00732740(region, extent, 0x1002) || fn_00734810(region) - 1 < extent)
			return -2;
		block = region + 0x28;
		if (frontier < block || frontier > end)
			return -2;
	}
	if (block == end)
		return 0;
	if (block == frontier)
	{
		long span = end - frontier;
		*(int *)(state + 3) = 0;
		*(long *)(state + 4) = span;
		check = 0;
	}
	else
	{
		unsigned long index = (unsigned char)block[-1];
		if (index >= 126)
			return -2;
		*(unsigned long *)(state + 4) = index * 8 + 7;
	}
	state[0] = block;
	*(int *)(state + 2) = 4;
	state[5] = 0;
	state[6] = 0;
	if (check)
	{
		int result = fn_00731a00(state[8], block);
		*(int *)(state + 3) = result;
		if (result == -1)
			return -2;
	}
	return 1;
}

int __fastcall fn_00731c80(char *region, char *pool, char *block);

// HYPOTHESIS: state[0] is the iterator, state[8] the owning pool.
// A final free span starts at the frontier held at region + 0x14.
// FUNCTION: STARFLEETOP 0x00731900
int __fastcall fn_00731900(char *region, char **state, int check)
{
	char *block;
	char *&end = *(char **)(region + 0x10);
	char *&frontier = *(char **)(region + 0x14);
	if (state[0])
	{
		if (state[0] == frontier)
			block = end;
		else
		{
			block = state[0] + *(unsigned long *)(region + 0x20) * 4;
			if ((block != end && block < region + 0x28) || block > frontier)
				return -2;
		}
	}
	else
	{
		unsigned long extent = (unsigned short)(end - region - 1);
		if (extent > 0xffff || !fn_00732740(region, extent, 0x1002) || fn_00734810(region) - 1 < extent)
			return -2;
		block = region + 0x28;
		if (frontier < block || frontier > end)
			return -2;
	}
	if (block == end)
		return 0;
	if (block == frontier)
	{
		long span = end - frontier;
		*(int *)(state + 3) = 0;
		*(long *)(state + 4) = span;
		check = 0;
	}
	else
	{
		unsigned long index = *(unsigned long *)(region + 0x20);
		if (index >= 251)
			return -2;
		*(unsigned long *)(state + 4) = index * 4;
	}
	state[0] = block;
	*(int *)(state + 2) = 4;
	state[5] = 0;
	state[6] = 0;
	if (check)
	{
		int result = fn_00731c80(region, state[8], block);
		*(int *)(state + 3) = result;
		if (result == -1)
			return -2;
	}
	return 1;
}

// HYPOTHESIS: walk at two rates to detect a cycle in this free list.
// FUNCTION: STARFLEETOP 0x00731a00
int __fastcall fn_00731a00(char *pool, char *block)
{
	char *fast = ((char **)(pool + 0x1fc))[(unsigned char)block[-1]];
	char *slow = fast;
	while (slow)
	{
		if (block == slow)
			return 0;
		slow = *(char **)slow;
		if (!slow)
			break;
		if (fast && (fast = *(char **)fast) != 0)
		{
			fast = *(char **)fast;
			if (fast == slow)
			{
				fn_00733b80(pool, 12);
				return -1;
			}
		}
	}
	return 1;
}

// HYPOTHESIS: tagged live blocks end in a pointer and a two-byte
// suffix. A free block uses all 14 size bits and has no suffix.
// FUNCTION: STARFLEETOP 0x00731a50
int __fastcall fn_00731a50(char *region, char **state)
{
	char *block = state[0];
	char *&end = *(char **)(region + 0x10);
	if (block)
	{
		block -= 2;
		unsigned short tag = *(unsigned short *)block;
		block += (tag & 1) ? (tag & 0x7ffc) : (tag & 0xfffc);
		if (block < region + 0x26 || block > end)
			return -2;
	}
	else
	{
		unsigned long extent = (unsigned short)(end - region + 9);
		if (extent > 0xffff || !fn_00732740(region, extent, 0x1002) || fn_00734810(region) - 1 < extent)
			return -2;
		block = region + 0x26;
	}
	if (block == end)
		return 0;
	state[0] = block + 2;
	*(int *)(state + 2) = (region[0xa] & 7) ? 2 : 4;
	unsigned short &tag = *(unsigned short *)block;
	*(int *)(state + 3) = tag & 1;
	if (*(int *)(state + 3))
	{
		*(long *)(state + 4) = (tag & 0x7ffc) - ((tag & 0x8000) ? 6 : 0) - 2;
		state[5] = (tag & 0x8000) ? *(char **)(block + (tag & 0x7ffc) - 6) : 0;
		*(int *)(state + 6) = (tag & 0x8000)
			? (unsigned char)(*(char **)(block + (tag & 0x7ffc) - 6))[6] : 0;
	}
	else
	{
		*(long *)(state + 4) = (tag & 0xfffc) - 2;
		state[5] = 0;
		state[6] = 0;
	}
	return 1;
}

// HYPOTHESIS: a type 1 region consists of the pool's fixed-length blocks.
// FUNCTION: STARFLEETOP 0x00731b90
int __fastcall fn_00731b90(char *region, char **state, int check)
{
	unsigned short size = *(unsigned short *)(state[8] + 0x2c);
	char *&end = *(char **)(region + 0x10);
	char *block;
	if (state[0])
	{
		block = state[0] + size;
		if (block != end && (block < region + 0x28 || block > end))
			return -2;
	}
	else
	{
		unsigned long extent = (unsigned short)(end - region - 1);
		if (extent > 0xffff || !fn_00732740(region, extent, 0x1002) || fn_00734810(region) - 1 < extent)
			return -2;
		char *entry = *(char **)(region + 0x0c);
		if (entry && (entry < region + 0x28 || entry > end - size))
			return -2;
		block = region + 0x28;
	}
	if (block == end)
		return 0;
	state[0] = block;
	*(int *)(state + 2) = 1;
	*(unsigned long *)(state + 4) = size;
	state[5] = 0;
	state[6] = 0;
	if (check)
	{
		int result = fn_00731c80(region, state[8], block);
		*(int *)(state + 3) = result;
		if (result == -1)
			return -2;
	}
	return 1;
}

// HYPOTHESIS: the list is bounded by the number of available slots.
// A result of -1 means corruption, 0 means the address is on the list.
// MATCH-ONLY: the kind is tested once per value, and the loop divides by an
// int copy of the length. One if, or one variable, changes the registers.
// FUNCTION: STARFLEETOP 0x00731c80
int __fastcall fn_00731c80(char *region, char *pool, char *block)
{
	unsigned short kind = *(unsigned short *)(region + 0x0a) & 7;
	unsigned short length = kind == 1 ? *(unsigned short *)(pool + 0x2c) : *(unsigned short *)(region + 0x20) << 2;
	char *end = kind == 1 ? *(char **)(region + 0x10) : *(char **)(region + 0x14);
	int size = length;
	char *entry = *(char **)(region + 0x0c);
	char *first = region + 0x28;
	char *last = end - length;
	unsigned short bytes = (unsigned short)(end - first);
	unsigned short count = bytes / length;
	if (bytes % length)
		return -1;
	while (entry)
	{
		if (entry < first || entry > last || !count-- || (unsigned short)(entry - first) % size)
			return -1;
		if (block == entry)
			return 0;
		entry = *(char **)entry;
	}
	return 1;
}

int __fastcall fn_00731ee0(char *pool);

int fn_00731e90(char *pool);

// HYPOTHESIS: traverse each pool once, holding its lock during the walk.
// Nested calls do not reacquire the deferred-free token.
// FUNCTION: STARFLEETOP 0x00731d40
int __stdcall fn_00731d40(char *pool)
{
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
		unsigned short mode = *(unsigned short *)(pool + 0x2a);
		if (mode & 2)
		{
			if (mode & 1)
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
						if (*(void **)(pool + 0xc0) && poolTakeToken((void **)(pool + 0xc0)))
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
		result = fn_00731e90(pool);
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

// HYPOTHESIS: the nine-word iterator records the current block and region.
// FUNCTION: STARFLEETOP 0x00731e90
int fn_00731e90(char *pool)
{
	char *state[9];
	int failed = 0;
	state[0] = 0;
	for (;;)
	{
		int result = fn_007315d0(pool, state, 0, 0);
		if (result == -1)
		{
			failed = 1;
			continue;
		}
		if (result == 1)
			continue;
		if (result || !fn_00731ee0(pool))
			failed = 1;
		break;
	}
	return !failed;
}

int __fastcall fn_00731f60(char *region, unsigned short type);
int __fastcall fn_00731fa0(char *pool);
int __fastcall fn_00731fe0(char *pool);

// FUNCTION: STARFLEETOP 0x00731ee0
int __fastcall fn_00731ee0(char *pool)
{
	int valid = 1;
	for (unsigned short kind = 0; kind < 7; ++kind)
	{
		if (kind == 3)
			continue;
		char **head = (char **)pool + kind;
		char *node = *head;
		if (node)
		{
			do
			{
				valid = fn_00731f60(*(char **)(node + 4), kind);
				if (!valid)
					goto done;
				node = *(char **)(node + 8);
			} while (node != *head);
			if (!valid)
				break;
		}
	}
	if (valid)
	{
		if (*(unsigned long *)(pool + 0x54) == 2)
		{
			if (!fn_00731fe0(pool))
				return 0;
		}
		else if (!fn_00731fa0(pool))
			return 0;
	}
done:
	return valid;
}

// HYPOTHESIS: the page type in dx selects the validation callback.
// FUNCTION: STARFLEETOP 0x00731f60
int __fastcall fn_00731f60(char *region, unsigned short type)
{
	int result = 0;
	switch (type)
	{
	case 0:
	case 2:
		return fn_00732060(region);
	case 1:
	case 5:
		return fn_00732110(region);
	case 3:
	case 4:
	case 6:
		result = 1;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00731fa0
int __fastcall fn_00731fa0(char *pool)
{
	for (unsigned int i = 0; i < 126; ++i)
	{
		char *block = ((char **)(pool + 0x1fc))[i];
		if (block)
		{
			if (*(char **)block)
				block = *(char **)block;
			if (fn_00731a00(pool, block) == -1)
				return 0;
		}
	}
	return 1;
}

// HYPOTHESIS: the page count across all bins must match the list at +0x14.
// FUNCTION: STARFLEETOP 0x00731fe0
int __fastcall fn_00731fe0(char *pool)
{
	int count = 0;
	for (unsigned int i = 0; i < 251; ++i)
	{
		char *page = ((char **)(pool + 0x1fc))[i];
		if (!page)
			continue;
		do
		{
			unsigned short tag = *(unsigned short *)(page + 0x0a);
			if ((tag & 0xfff8) != 0xcad0 || (tag & 7) >= 7 || *(unsigned int *)(page + 0x20) != i)
				return 0;
			page = *(char **)(page + 0x1c);
			++count;
		} while (page != ((char **)(pool + 0x1fc))[i]);
	}
	char *page = *(char **)(pool + 0x14);
	if (page)
	{
		do
		{
			page = *(char **)(page + 8);
			--count;
		} while (page != *(char **)(pool + 0x14));
	}
	return count == 0;
}
