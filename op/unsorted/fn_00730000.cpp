// Unit:      unsorted/fn_00730000.cpp
// Functions: 0x007301b0 to 0x00730f10, 9 in op/UNITS.tsv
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

#include <string.h>

char *__fastcall fn_0072f7c0(char *pool, unsigned short kind, unsigned long size,
                            unsigned long flags, unsigned long index);
char *__fastcall fn_00730540(char *pool, unsigned long flags, unsigned long size);
void __fastcall fn_00730340(char *block, int *);

// HYPOTHESIS: the size class is stored in the byte before the user
// pointer. A short tail is released into its own smaller free list.
// FUNCTION: STARFLEETOP 0x007301b0
char *__fastcall fn_007301b0(char *pool, unsigned long flags, unsigned long size)
{
	if ((unsigned short)size < 4)
		size = 4;
	unsigned int index = (unsigned short)size >> 3;
	char **head = (char **)(pool + 0x1fc) + index;
	char *block = *head;
	if (block)
	{
		char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
		*head = *(char **)block;
		++*(unsigned short *)(page + 8);
		if (flags & 1)
			memset(block, 0, index * 8 + 7);
		return block;
	}
	unsigned short span = (unsigned short)(index * 8 + 8);
	char *entry = *(char **)(pool + 0x10);
	char *page;
	if (entry)
	{
		page = *(char **)(entry + 4);
		char *&end = *(char **)(page + 0x10);
		char *&next = *(char **)(page + 0x14);
		if ((unsigned short)(end - next) >= span)
			goto take;
		// MATCH-ONLY: the bounds are read as integers here. Read as pointers,
		// they share one register with rest, and the original has a copy.
		if (*(unsigned short *)entry && *(int *)(page + 0x14) != *(int *)(page + 0x10))
		{
			if (*(int *)(page + 0x10) - *(int *)(page + 0x14) >= 12)
			{
				char *rest = next;
				int released = 0;
				unsigned short left = *(unsigned short *)(page + 0x10) - (unsigned short)*(int *)(page + 0x14);
				int tail = (left - 8) >> 3;
				rest[-1] = (char)tail;
				++*(unsigned short *)(page + 8);
				fn_00730340(rest, &released);
				next += tail * 8 + 8;
			}
			*(unsigned short *)entry = 0;
		}
	}
	if (!(flags & 0x10) && fn_0072f7c0(pool, 4, 0xfff0, 0, 0))
	{
		page = *(char **)(*(char **)(pool + 0x10) + 4);
	take:
		block = *(char **)(page + 0x14);
		block[-1] = (char)index;
		*(char **)(page + 0x14) += span;
		++*(unsigned short *)(page + 8);
		if (flags & 1)
			memset(block, 0, index * 8 + 7);
		return block;
	}
	return fn_00730540(pool, flags & ~2UL, size);
}

// HYPOTHESIS: each 64K page has a descriptor at +0x10, and the
// byte immediately preceding a block indexes a table of free lists.
// FUNCTION: STARFLEETOP 0x00730340
void __fastcall fn_00730340(char *block, int *)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	char **head = (char **)(*(char **)page + 0x1fc) + (unsigned char)block[-1];
	*(char **)block = *head;
	*head = block;
	--*(unsigned short *)(page + 8);
}

extern unsigned long g_00c7fe98;
unsigned long fn_00732710();
unsigned long __fastcall fn_00734810(void *memory);
int __fastcall fn_007344b0(char *pool, char *block, unsigned long size, unsigned long flags);

// HYPOTHESIS: type 5 groups blocks by their rounded size in words.
// Try extending a short page before requesting a fresh one.
// HYPOTHESIS: not exact. The original copies first to page before the null
// test and tests the copy; here first is tested and the copy follows.
// Tried: testing page in any form (chained assignment, do-while, first as an
// integer, reading the list head twice) keeps pool in ebx and spills first, 25%.
// FUNCTION: STARFLEETOP 0x00730370
char *__fastcall fn_00730370(char *pool, unsigned long flags, unsigned long size)
{
	char *grow = 0;
	unsigned long index = (unsigned short)(size + 3) >> 2;
	char *first;
	char *page;
	char *block;
retry:
	first = ((char **)(pool + 0x1fc))[index];
	if (!first)
		goto expand;
	page = first;
scan:
	block = *(char **)(page + 0xc);
	if (block)
		*(char **)(page + 0xc) = *(char **)block;
	else if (*(unsigned long *)(page + 0x14) < *(unsigned long *)(page + 0x10))
	{
		block = *(char **)(page + 0x14);
		*(char **)(page + 0x14) = block + (index << 2);
	}
	else
	{
		if (!grow && fn_00734810(page) < 0xfff0)
			grow = page;
		page = *(char **)(page + 0x1c);
		if (page != first)
			goto scan;
		goto expand;
	}
	((char **)(pool + 0x1fc))[index] = page;
	++*(unsigned short *)(page + 8);
	if (flags & 1)
		memset(block, 0, index << 2);
	return block;
expand:
	if (!index)
	{
		index = 1;
		goto retry;
	}
	if (grow)
	{
		unsigned long old = fn_00734810(grow);
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		if (fn_007344b0(pool, grow, old + g_00c7fe98 - 16, 0x1000))
		{
			unsigned long extent = fn_00734810(grow);
			if (extent > old)
			{
				char *next = *(char **)(grow + 0x14);
				*(char **)(grow + 0x10) = next + (extent - (unsigned long)next + (unsigned long)grow) / (index << 2) * (index << 2);
				*(unsigned long *)(pool + 0x34) += extent - old;
				((char **)(pool + 0x1fc))[index] = grow;
				goto retry;
			}
		}
	}
	if (!(flags & 0x10))
	{
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		if (fn_0072f7c0(pool, 5, g_00c7fe98 - 16, 0, index))
			goto retry;
	}
	return fn_00730540(pool, flags & ~2UL, size);
}

int __fastcall fn_0072fb10(char *page, int release);

// FUNCTION: STARFLEETOP 0x00730510
void __fastcall fn_00730510(char *block, int *result)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	*(char **)block = *(char **)(page + 0x0c);
	*(char **)(page + 0x0c) = block;
	if (!--*(unsigned short *)(page + 8))
		*result = fn_0072fb10(page, 0);
}

char *__fastcall fn_0072fcd0(char *pool, unsigned long flags, unsigned long size);
char *__fastcall fn_00730660(char *page, unsigned short size, unsigned long flags);

// HYPOTHESIS: bits 4 and 5 disable expansion and large allocations,
// respectively. After growing the list, try just the newly added node.
// FUNCTION: STARFLEETOP 0x00730540
char *__fastcall fn_00730540(char *pool, unsigned long flags, unsigned long size)
{
	unsigned short kind = (unsigned short)(flags & 2);
	unsigned short rounded = (unsigned short)((size + 9) & 0xfff8);
	unsigned short need = rounded > 16 ? rounded : 16;
	char *node = ((char **)pool)[kind];
	char *end;
	if (!node)
		goto expand;
	end = node;
scan:
	if (need <= *(unsigned short *)node)
	{
		char *page = *(char **)(node + 4);
		char *block = fn_00730660(page, need, flags);
		if (block)
		{
			((char **)pool)[kind] = node;
			return block;
		}
	}
	node = *(char **)(node + 8);
	if (node != end)
		goto scan;
expand:
	if (!(flags & 0x10) && fn_0072f7c0(pool, kind, *(unsigned short *)(pool + 0x30), 0, 0))
	{
		node = ((char **)pool)[kind];
		end = *(char **)(node + 8);
		goto scan;
	}
	if (!(flags & 0x20))
	{
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		unsigned long quantum = g_00c7fe98;
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		if (*(unsigned long *)(pool + 0x34) + ((unsigned short)(need + quantum - 1) & (unsigned short)~(g_00c7fe98 - 1)) <=
		    *(unsigned long *)(pool + 0x3c))
			return fn_0072fcd0(pool, flags, need);
	}
	return 0;
}

// HYPOTHESIS: walk the circular list starting at the saved cursor.
// A block too small to split is removed whole. Otherwise use its tail.
// FUNCTION: STARFLEETOP 0x00730660
char *__fastcall fn_00730660(char *page, unsigned short size, unsigned long flags)
{
	unsigned short largest = 0;
	char *entry = *(char **)(page + 0x0c);
	char *first = entry;
	unsigned short current;
	while ((current = *(unsigned short *)entry) < size)
	{
		if (current > largest)
			largest = current;
		entry = *(char **)(entry + 2);
		if (entry == first)
		{
			*(unsigned short *)*(char **)(page + 4) = largest & 0xfffc;
			return 0;
		}
	}
	unsigned short left = (current & 0xfffc) - size;
	char *block;
	if (left < *(unsigned short *)(page + 0x14))
	{
		block = entry;
		entry = *(char **)(block + 2);
		*(char **)(*(char **)(block + 6) + 2) = *(char **)(block + 2);
		*(char **)(*(char **)(block + 2) + 6) = *(char **)(block + 6);
		*(unsigned short *)block |= 1;
		size = *(unsigned short *)block & 0xfffc;
		block[size] |= 2;
	}
	else
	{
		block = entry + left;
		*(unsigned short *)(block - 2) = left;
		*(unsigned short *)entry = left | 2;
		entry = *(char **)(entry + 2);
		block[size] |= 2;
		*(unsigned short *)block = size | 1;
	}
	*(char **)(page + 0x0c) = entry;
	if (flags & 1)
		memset(block + 2, 0, size - 2);
	++*(unsigned short *)(page + 8);
	return block + 2;
}

#include <windows.h>

extern int g_00c7fe7c;
void fn_00733550();    // HYPOTHESIS: folded no-argument yield, Sleep(0).
void fn_00733610(char *pool);
int __fastcall fn_00733b80(void *address, int error);
int fn_00733580(char *pool, char *block);
int __fastcall fn_007332b0(char *pool);
void __fastcall fn_007332e0(char *pool);
typedef void (__fastcall *RegionFree)(char *, int *);
extern RegionFree g_0088e290[];

// HYPOTHESIS: the bottom three bits of the page tag select the free
// routine. Its output flag suppresses a second deferred-free drain.
// FUNCTION: STARFLEETOP 0x00730740
int __stdcall fn_00730740(char *block)
{
	char *base = (char *)((unsigned long)block & 0xffff0000);
	if ((*(unsigned short *)(base + 0x1a) & 0xfff8) != 0xcad0)
	{
		fn_00733b80(block, 14);
		return 0;
	}
	char *pool = *(char **)(base + 0x10);
	int handled = 0;
	if ((pool[0x2a] & 2) && fn_00733580(pool, block))
		return 1;
	unsigned short lockFlags;
	if (g_00c7fe7c && ((lockFlags = *(unsigned short *)(pool + 0x2a)) & 2))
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
	g_0088e290[base[0x1a] & 7](block, &handled);
	if (!handled && !*(long *)(pool + 0xc4))
	{
		if (*(char **)(pool + 0xc8))
			fn_00733610(pool);
		*(long *)(pool + 0xc0) = 1;
	}
	if (g_00c7fe7c && (pool[0x2a] & 2))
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
	return 1;
}

// HYPOTHESIS: free a block of a variable-size page. The size word before the block has two flags:
// 1 for a block in use, 2 for a preceding block in use. The block is joined with its free
// neighbours, and it enters the free list only when the preceding block did not absorb it.
// FUNCTION: STARFLEETOP 0x00730900
void __fastcall fn_00730900(char *block, int *result)
{
	char *entry = block - 2;
	char *page = (char *)((unsigned long)entry & 0xffff0000) + 0x10;
	int separate = 1;
	if (!(*(unsigned short *)entry & 2))
	{
		char *freed = entry;
		entry -= *(unsigned short *)(entry - 2);
		*(unsigned short *)entry += *(unsigned short *)freed & 0xfffc;
		separate = 0;
	}
	else
		*(unsigned short *)entry &= 0xfffe;
	char *next = entry + (*(unsigned short *)entry & 0xfffc);
	if (!(*(unsigned short *)next & 1))
	{
		*(unsigned short *)entry += *(unsigned short *)next & 0xfffc;
		if (next == *(char **)(page + 0x0c))
			*(char **)(page + 0x0c) = entry;
		*(char **)(*(char **)(next + 6) + 2) = *(char **)(next + 2);
		*(char **)(*(char **)(next + 2) + 6) = *(char **)(next + 6);
		next = entry + (*(unsigned short *)entry & 0xfffc);
	}
	unsigned short available = *(unsigned short *)entry & 0xfffc;
	*(unsigned short *)(next - 2) = available;
	unsigned short *largest = *(unsigned short **)(page + 4);
	if (available > *largest)
		*largest = *(unsigned short *)entry & 0xfffc;
	*(unsigned short *)next &= 0xfffd;
	if (separate)
	{
		char *last = *(char **)(page + 0x10);
		if (*(char **)(last + 2) != last)
			(*(unsigned short **)(page + 4))[1] &= 0x7fff;
		last = *(char **)(page + 0x10);
		*(char **)(entry + 6) = last;
		*(char **)(entry + 2) = *(char **)(last + 2);
		*(char **)(*(char **)(last + 2) + 6) = entry;
		*(char **)(last + 2) = entry;
	}
	if (!--*(unsigned short *)(page + 8))
		*result = fn_0072fb10(page, 0);
}

unsigned long fn_00731270(void *memory);
unsigned short __fastcall fn_00730c80(char **result, char *block, unsigned long size, unsigned long flags);
char *__stdcall fn_0072fff0(char *pool, unsigned long size, unsigned long flags);

// HYPOTHESIS: flag 8 forbids moving the block. Otherwise a failed
// in-place resize is retried as an allocation and prefix copy.
// FUNCTION: STARFLEETOP 0x00730a00
char *__stdcall fn_00730a00(char *block, unsigned long size, unsigned long flags)
{
	char *page = (char *)((unsigned long)block & 0xffff0000);
	if ((*(volatile unsigned short *)(page + 0x1a) & 0xfff8) != 0xcad0)
	{
		fn_00733b80(block, 14);
		return 0;
	}
	struct PageFlags { unsigned short kind : 3; };
	unsigned short kind = ((PageFlags *)(page + 0x1a))->kind;
	char *pool = *(char **)(page + 0x10);
	unsigned short copy;
	if (kind != 3 && size && (pool[0x2a] & 2) && !g_00c7fe7c)
	{
		void **busy = (void **)(pool + 0xc0);
		if (!*(void *volatile *)busy || !poolTakeToken(busy))
		{
			unsigned long old = fn_00731270(block);
			copy = (unsigned short)(size < old ? size : old);
			goto resize;
		}
	}
	unsigned short lockFlags;
	if (g_00c7fe7c && ((lockFlags = *(unsigned short *)(pool + 0x2a)) & 2))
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
	copy = fn_00730c80((flags & 8) ? 0 : &block, block, size, flags);
	if (kind != 3 && size && !*(long *)(pool + 0xc4))
	{
		if (*(char **)(pool + 0xc8))
			fn_00733610(pool);
		*(long *)(pool + 0xc0) = 1;
	}
	if (g_00c7fe7c && (pool[0x2a] & 2))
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
resize:
	if (!copy)
		return block;
	if (!(flags & 8))
	{
		char *newBlock = fn_0072fff0(pool, size, flags);
		if (newBlock)
		{
			memcpy(newBlock, block, copy);
			fn_00730740(block);
		}
		return newBlock;
	}
	if (size)
		fn_00733b80(pool, 5);
	return 0;
}

int __fastcall fn_007310b0(char *block, unsigned long size);
int __fastcall fn_00730f10(char *page, char **result, unsigned long size, unsigned long flags);

// HYPOTHESIS: a zero return means no copy is required. Otherwise the
// result limits the prefix to copy to a replacement block.
// FUNCTION: STARFLEETOP 0x00730c80
unsigned short __fastcall fn_00730c80(char **result, char *block, unsigned long size, unsigned long flags)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	if (!size)
	{
		fn_00733b80(*(char **)page, 4);
		if (result)
		{
			*result = 0;
			return 0;
		}
		return 1;
	}
	unsigned short pageFlags = *(unsigned short *)(page + 0xa);
	switch (pageFlags & 7)
	{
	case 4:
	case 5:
		{
			unsigned short old;
			unsigned long index, wanted;
			if (((unsigned char)pageFlags & 7) == 4)
			{
				index = (unsigned char)block[-1];
				old = (unsigned short)(index * 8 + 7);
				wanted = (size > 4 ? size : 4) >> 3;
			}
			else
			{
				index = *(unsigned long *)(page + 0x20);
				old = (unsigned short)(index * 4);
				wanted = (unsigned short)(size + 3) >> 2;
			}
			if ((flags & 8) ? size <= old :
			    size <= *(unsigned short *)(*(char **)page + 0x2e) && index == wanted)
			{
				if ((flags & 1) && (unsigned short)size < old)
					memset(block + (unsigned short)size, 0, old - (unsigned short)size);
				break;
			}
			return (unsigned short)(size < old ? size : old);
		}
	case 0:
	case 2:
		{
			unsigned short &tag = *(unsigned short *)(block - 2);
			unsigned short old = (tag & 0x7ffc) - 2;
			if (tag & 0x8000)
				old -= 6;
			if (size > old && size > *(unsigned short *)(*(char **)page + 0x32))
				return old;
			if (!fn_007310b0(block - 2, size))
				return old;
			if (flags & 1)
			{
				unsigned short now = (tag & 0x7ffc) - 2;
				if ((unsigned short)size > old)
					memset(block + old, 0, now - old);
				else if ((unsigned short)size < now)
					memset(block + (unsigned short)size, 0, now - (unsigned short)size);
			}
			break;
		}
	case 1:
		{
			unsigned short old = *(unsigned short *)(*(char **)page + 0x2c);
			if (size > old)
				return old;
			if ((flags & 1) && (unsigned short)size < old)
				memset(block + (unsigned short)size, 0, old - (unsigned short)size);
			break;
		}
	case 3:
		if ((!result || size > *(unsigned short *)(*(char **)page + 0x32)) && !*(long *)(page + 0x10))
		{
			if (!fn_00730f10(page, result, size, flags) && !result)
				return 1;
			break;
		}
		else
		{
			unsigned long old = fn_00731270(block);
			return (unsigned short)(size < old ? size : old);
		}
	default:
		return result ? *result = 0, 0 : 1;
	}
	return 0;
}

char *__fastcall fn_00734420(char *pool, char *block, unsigned long size, unsigned long flags);

// HYPOTHESIS: the caller allows a movable allocation only when it
// supplies an output pointer. The user block starts after the header.
// FUNCTION: STARFLEETOP 0x00730f10
int __fastcall fn_00730f10(char *page, char **result, unsigned long size, unsigned long flags)
{
	int ok = 1;
	int held = *(long *)(page + 0xc) != 0;
	char *entry = *(char **)(page + 4);
	char *pool = *(char **)page;
	unsigned long previous = fn_00734810(page);
	size += 0x28;
	flags = ((flags & 5) << 8) | *(unsigned short *)(pool + 0x2a);
	if (!held && (*(unsigned short *)(pool + 0x2a) & 2))
	{
		int spins = 50;
		while (!g_00c7fe7c)
		{
			void **busy = (void **)(pool + 0xc0);
			if (*(void *volatile *)busy && poolTakeToken(busy))
				break;
			if (!spins--)
			{
				fn_00733550();
				spins = 50;
			}
		}
	}
	char *block;
	if (result)
	{
		while (!(block = fn_00734420(pool, page, size, flags | 0x2000)))
		{
			if (!fn_00733b80(pool, 2))
				break;
		}
		if (!block)
		{
			*result = block;
			ok = 0;
		}
	}
	else if (fn_007344b0(pool, page, size, flags | 0x2000))
		block = page;
	else
		ok = 0;
	if (ok)
	{
		if (block != page)
		{
			*(char **)(entry + 4) = block;
			*result = block + 0x28;
		}
		*(unsigned long *)(pool + 0x34) += fn_00734810(block) - previous;
	}
	if (!held && !*(long *)(pool + 0xc4))
	{
		if (*(char **)(pool + 0xc8))
			fn_00733610(pool);
		*(long *)(pool + 0xc0) = 1;
	}
	return ok;
}
