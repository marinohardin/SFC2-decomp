// Unit:      unsorted/fn_0072F000.cpp
// Functions: 0x0072f020 to 0x0072fff0, 20 in op/UNITS.tsv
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

// HYPOTHESIS: only the member at 0x0072f020 is declared.
namespace CryptoPP { class DSABase
{
public:
	virtual unsigned int MaxDigestLength() const;
};
}

// FUNCTION: STARFLEETOP 0x0072f020
unsigned int CryptoPP::DSABase::MaxDigestLength() const
{
	return 0xffffffff;
}

// HYPOTHESIS: the low two bits of the returned value are flags.
unsigned long __stdcall fn_00731300(void *memory);

extern char *g_00c7fe34;
unsigned long __stdcall fn_0072f1c0(char *pool);

unsigned long __stdcall fn_007313f0(char *pool);

#include <malloc.h>

int __stdcall fn_00732150(char *expected, char *block);
int __stdcall fn_00731450(char *pool, char **state);

// HYPOTHESIS: the state of the heap walk below. [0] is the current entry, [3] is not 0 when
// it is in use and [4] is its size.
extern char *g_00c7fe00[9];

// HYPOTHESIS: the argument and the results are those of the C library's _heapwalk.
// FUNCTION: STARFLEETOP 0x0072f030
int fn_0072f030(_HEAPINFO *info)
{
	if (!g_00c7fe34)
		return _HEAPEMPTY;
	if (info && (!info->_pentry || fn_00732150(g_00c7fe34, (char *)info->_pentry)))
	{
		if (!info->_pentry)
			g_00c7fe00[0] = 0;
		switch (fn_00731450(g_00c7fe34, g_00c7fe00))
		{
		case 0:
			return _HEAPEND;
		case 1:
			info->_pentry = (int *)g_00c7fe00[0];
			info->_size = (size_t)g_00c7fe00[4];
			info->_useflag = g_00c7fe00[3] != 0;
			return _HEAPOK;
		default:
			return _HEAPBADNODE;
		}
	}
	return _HEAPBADPTR;
}

// FUNCTION: STARFLEETOP 0x0072f0c0
unsigned long fn_0072f0c0(unsigned long *first, unsigned long *second)
{
	if (!g_00c7fe34)
		return 0;
	unsigned long value = fn_007313f0(g_00c7fe34);
	if (first)
		*first = value;
	if (second)
		*second = value;
	return value;
}

// FUNCTION: STARFLEETOP 0x0072f0f0
int fn_0072f0f0()
{
	if (g_00c7fe34)
		fn_0072f1c0(g_00c7fe34);
	return 0;
}

// FUNCTION: STARFLEETOP 0x0072f110
unsigned long fn_0072f110(void *memory)
{
	return fn_00731300(memory) & ~3UL;
}

int __stdcall fn_00731d40(char *pool);

// FUNCTION: STARFLEETOP 0x0072f120
int fn_0072f120()
{
	if (!g_00c7fe34)
		return -1;
	return fn_00731d40(g_00c7fe34) ? -2 : -4;
}

// FUNCTION: STARFLEETOP 0x0072f140
void fn_0072f140()
{
	fn_0072f120();
}

extern unsigned long g_0088e2b8;
extern char *g_00c7fe34;
extern void (*g_00c7fe24)();
char *fn_00731380();
char *__stdcall fn_0072fff0(char *pool, unsigned long size, unsigned long flags);
int fn_00731340(unsigned int size, int checkMode);

// HYPOTHESIS: the callback at 0x00c7fe24 handles a failed allocation.
// FUNCTION: STARFLEETOP 0x0072f150
char *fn_0072f150(unsigned long size, unsigned long flags, char *pool)
{
	if (!size)
		size = 1;
	if (g_0088e2b8 & 8)
		flags |= 1;
	if (!g_00c7fe34)
		fn_00731380();
	for (;;)
	{
		if (!pool)
			pool = g_00c7fe34;
		if (pool)
		{
			char *block = fn_0072fff0(pool, size, flags);
			if (block)
				return block;
		}
		if (fn_00731340(size, 0))
			continue;
		if (!g_00c7fe24)
			return 0;
		g_00c7fe24();
	}
}

#include <windows.h>

extern int g_00c7fe7c;
void fn_00733550();    // HYPOTHESIS: folded no-argument yield, Sleep(0).
void fn_00733610(char *pool);
int __fastcall fn_007332b0(char *pool);
void __fastcall fn_007332e0(char *pool);
int __fastcall fn_00733b80(void *address, int error);
unsigned long __fastcall fn_0072f320(char *pool);

// HYPOTHESIS: traverse each pool once, summing the bytes trimmed.
// Nested calls do not reacquire the deferred-free token.
// FUNCTION: STARFLEETOP 0x0072f1c0
unsigned long __stdcall fn_0072f1c0(char *pool)
{
	unsigned long result = 0;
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
		unsigned short lockFlags = *(unsigned short *)(pool + 0x2a);
		if (lockFlags & 2)
		{
			if (lockFlags & 1)
			{
				if (!fn_007332b0(pool))
					return (unsigned long)-1;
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
		result += fn_0072f320(pool);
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

int __fastcall fn_0072fb10(char *page, int release);
extern void (__fastcall *g_00c7fe28)(char *pool, unsigned short mask);

// HYPOTHESIS: trim empty regions and report how far the pool byte count fell.
// FUNCTION: STARFLEETOP 0x0072f320
unsigned long __fastcall fn_0072f320(char *pool)
{
	unsigned long before = *(unsigned long *)(pool + 0x34);
	for (unsigned short i = 0; i < 7; ++i)
	{
		char *entry = ((char **)pool)[i];
		if (!entry || i == 3 || i == 4)
			continue;
		char *first = 0;
		do
		{
			char *page = *(char **)(entry + 4);
			char *next = *(char **)(entry + 8);
			if (!*(unsigned short *)(page + 8))
			{
				if (!fn_0072fb10(page, 1))
					goto done;
				if (entry == next)
					next = 0;
			}
			else if (!first)
				first = entry;
			entry = next;
		} while (entry != first);
	}
	if (g_00c7fe28)
		g_00c7fe28(pool, 0xffff);
done:
	return before - *(unsigned long *)(pool + 0x34);
}

extern int g_0088e20c;
unsigned long fn_0072f550(char *pool, unsigned short kind, unsigned long requested);

// HYPOTHESIS: type 1 requires a fixed block size. All other requests
// use type 6. Return the number of bytes actually added to the pool.
// FUNCTION: STARFLEETOP 0x0072f3d0
unsigned long __stdcall fn_0072f3d0(char *pool, unsigned long requested, int type)
{
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return (unsigned long)-1;
	}
	g_0088e20c = 1;
	unsigned short kind;
	switch (type)
	{
	case 1:
		kind = 1;
		if (!*(unsigned short *)(pool + 0x2c))
		{
			fn_00733b80(pool, 4);
			return (unsigned long)-1;
		}
		break;
	default:
		kind = 6;
	}
	unsigned short lockFlags = *(unsigned short *)(pool + 0x2a);
	if (lockFlags & 2)
	{
		if (lockFlags & 1)
		{
			if (!fn_007332b0(pool))
				return (unsigned long)-1;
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
	unsigned long total = fn_0072f550(pool, kind, requested);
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
	return total;
}

extern unsigned long g_00c7fe98;
unsigned long fn_00732710();
unsigned long __fastcall fn_00734810(void *memory);
char *__fastcall fn_0072f7c0(char *pool, unsigned short kind, unsigned long size,
                            unsigned long flags, unsigned long index);

// HYPOTHESIS: type 6 uses the cached system page size less the region header.
// FUNCTION: STARFLEETOP 0x0072f550
unsigned long fn_0072f550(char *pool, unsigned short kind, unsigned long requested)
{
	unsigned long total = 0;
	while (total < requested)
	{
		unsigned long size;
		if (kind == 6)
		{
			if (!g_00c7fe98)
				g_00c7fe98 = fn_00732710();
			size = g_00c7fe98 - 16;
		}
		else
			size = *(unsigned short *)(pool + 0x30);
		char *region = fn_0072f7c0(pool, kind, size, 0, 0);
		if (!region)
			break;
		total += fn_00734810(region);
	}
	return total;
}

int __fastcall fn_007344b0(char *pool, char *block, unsigned long size, unsigned long flags);
char *__fastcall fn_00733e20(char *pool, unsigned long size, unsigned long flags);

// HYPOTHESIS: the 16-byte region descriptor, only the fields used here.
struct RegionDescriptor
{
	unsigned short tag;
	unsigned short flags;
	char *page;
	RegionDescriptor *next;
	RegionDescriptor *previous;
};

// HYPOTHESIS: refill the free list of 16-byte region descriptors.
// The first slab is part of the pool, later slabs have a 4-byte link.
// FUNCTION: STARFLEETOP 0x0072f5b0
int __fastcall fn_0072f5b0(char *pool)
{
	unsigned long previous = 0;
	char *slab = 0;
	RegionDescriptor *begin = 0;
	RegionDescriptor *last = 0;
	unsigned long extent;
	if (*(char **)(pool + 0x5f0))
	{
		previous = fn_00734810(pool);
		if (previous < 0xfff0)
		{
			unsigned long target = previous + (unsigned short)previous;
			if (target >= 0xfff0)
				target = 0xfff0;
			if (fn_007344b0(pool, pool, target, *(unsigned short *)(pool + 0x2a) | 0x1080))
			{
				begin = (RegionDescriptor *)(pool + 0x5fc) + (previous - 0x5fc) / 16;
				*(unsigned long *)(pool + 0x34) -= previous;
			}
		}
	}
	else
	{
		*(unsigned long *)(pool + 0x34) -= fn_00734810(pool);
		begin = (RegionDescriptor *)(pool + 0x5ec);
	}
	if (begin)
	{
		extent = fn_00734810(pool);
		last = (RegionDescriptor *)(pool + 0x5ec) + (extent - 0x5fc) / 16;
	}
	else
	{
		slab = *(char **)(pool + 0x5e8);
		if (slab)
		{
			previous = fn_00734810(slab);
			if (previous < 0xfff0)
			{
				unsigned long target = previous + (unsigned short)previous;
				// MATCH-ONLY: never true here. The compiler drops the test, but
				// target stays a variable, which the register choice needs.
				if (previous >= 0xfff0)
					target = 0xfff0;
				if (fn_007344b0(pool, slab, target, *(unsigned short *)(pool + 0x2a) | 0x1080))
				{
					begin = (RegionDescriptor *)(slab + 0x14) + (previous - 0x14) / 16;
					goto external;
				}
			}
		}
		{
			previous = 0;
			if (!g_00c7fe98)
				g_00c7fe98 = fn_00732710();
			unsigned long size = g_00c7fe98 - 16;
			slab = fn_00733e20(pool, size, *(unsigned short *)(pool + 0x2a) | 0x1080);
			while (!slab)
			{
				if (!fn_00733b80(pool, 2))
					return *(char **)(pool + 0x1c) != 0;
				slab = fn_00733e20(pool, size, *(unsigned short *)(pool + 0x2a) | 0x1080);
			}
			*(char **)slab = *(char **)(pool + 0x5e8);
			*(char **)(pool + 0x5e8) = slab;
			begin = (RegionDescriptor *)(slab + 4);
		}
	}
	if (!last)
	{
	external:
		*(unsigned long *)(pool + 0x34) -= previous;
		extent =fn_00734810(slab);
		last = (RegionDescriptor *)(slab + 4) + (extent - 0x14) / 16;
	}
	*(unsigned long *)(pool + 0x34) += extent;
	RegionDescriptor *head = *(RegionDescriptor **)(pool + 0x1c);
	do
	{
		begin->flags |= 0x7000;
		begin->next = head;
		head = begin;
	} while (begin++ < last);
	*(RegionDescriptor **)(pool + 0x1c) = head;
	return 1;
}

// FUNCTION: STARFLEETOP 0x0072f780
char *__fastcall fn_0072f780(char *pool)
{
	char *entry = *(char **)(pool + 0x1c);
	if (!entry && !fn_0072f5b0(pool))
		return 0;
	entry = *(char **)(pool + 0x1c);
	*(char **)(pool + 0x1c) = *(char **)(entry + 8);
	*(int *)(entry + 4) = -1;
	return entry;
}

// HYPOTHESIS: the list head at +0x1c and the link at +0x08 are pointers.
// FUNCTION: STARFLEETOP 0x0072f7b0
void __fastcall fn_0072f7b0(char *pool, char *entry)
{
	*(char **)(entry + 8) = *(char **)(pool + 0x1c);
	*(char **)(pool + 0x1c) = entry;
}

#include <string.h>

unsigned short __fastcall fn_0072fcb0(char *entry, unsigned long flags);
unsigned short __fastcall fn_0072fe50(char *pool, char *page, unsigned long size);
unsigned short __fastcall fn_0072ff10(char *page, unsigned long size);
unsigned short __fastcall fn_0072ff90(char *region, unsigned long size);
unsigned short __fastcall fn_0072ffb0(char *page, unsigned long size, unsigned long count);
int __fastcall fn_00734160(char *pool, void *memory);

static inline unsigned long AllocatorPageSize()
{
	if (!g_00c7fe98)
		g_00c7fe98 = fn_00732710();
	return g_00c7fe98;
}

// HYPOTHESIS: type 6 is the ring of cached regions. Each entry carries
// a capacity and type. Type 5 also has a ring for its individual size.
// HYPOTHESIS: only the call of 0x0072fcb0 differs. The original loads all
// of flags into edx, so that function takes an unsigned long, not a byte.
// FUNCTION: STARFLEETOP 0x0072f7c0
char *__fastcall fn_0072f7c0(char *pool, unsigned short kind, unsigned long size,
                   unsigned long flags, unsigned long index)
{
	int fresh = 0;
	char *entry;
	char *page;
	if (kind != 6)
	{
		if (*(unsigned long *)(pool + 0x40) && !*(char **)(pool + 0x18) &&
		    size <= AllocatorPageSize() - 16)
			fn_0072f550(pool, 6, *(unsigned long *)(pool + 0x40));
		char *cached = *(char **)(pool + 0x18);
		if (cached)
		{
			entry = *(char **)(cached + 8);
			page = *(char **)(entry + 4);
			unsigned long capacity = fn_00734810(page);
			if (kind != 5 && size > capacity)
				goto allocate;
			if (entry == *(char **)(entry + 8))
				*(char **)(pool + 0x18) = 0;
			else
			{
				*(char **)(*(char **)(entry + 0xc) + 8) = *(char **)(entry + 8);
				*(char **)(*(char **)(entry + 8) + 0xc) = *(char **)(entry + 0xc);
			}
			if (flags & 1)
				memset(page + 0x28, 0, capacity - 0x28);
			*(unsigned long *)(pool + 0x48) -= capacity;
			goto initialize;
		}
	}
allocate:
	{
		unsigned long pageSize = AllocatorPageSize();
		unsigned long rounded = (size + pageSize - 1) & ~(AllocatorPageSize() - 1);
		if (*(unsigned long *)(pool + 0x34) + rounded > *(unsigned long *)(pool + 0x3c))
		{
			fn_00733b80(pool, 7);
			return 0;
		}
		if (!*(long *)(pool + 0xc4))
		{
			if (*(char **)(pool + 0xc8))
				fn_00733610(pool);
			*(long *)(pool + 0xc0) = 1;
		}
		unsigned long mode = kind == 3 ? ((flags & 1) | 0x20) << 8 : 0x1000;
		page = fn_00733e20(pool, size, *(unsigned short *)(pool + 0x2a) | mode);
		if (pool[0x2a] & 2)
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
		if (!page)
			return 0;
		fresh = 1;
	}
initialize:
	*(char **)page = pool;
	*(unsigned short *)(page + 0xa) = kind | 0xcad0;
	*(unsigned short *)(page + 8) = 0;
	unsigned long extent = fn_00734810(page);
	unsigned short tag;
	switch (kind)
	{
	case 5:
		tag = fn_0072ffb0(page, extent, index);
		break;
	case 4:
		tag = fn_0072ff90(page, extent);
		break;
	case 1:
		tag = fn_0072fe50(pool, page, extent);
		break;
	case 3:
		tag = fn_0072fcb0(page, flags);
		break;
	case 6:
		break;
	default:
		tag = fn_0072ff10(page, extent);
	}
	if (fresh)
		entry = fn_0072f780(pool);
	if (entry)
	{
		*(char **)(page + 4) = entry;
		*(char **)(entry + 4) = page;
		*(unsigned short *)entry = tag;
		*(unsigned short *)(entry + 2) = (unsigned short)((kind | 0xfff8) << 12);
		char *head = ((char **)pool)[kind];
		if (!head)
		{
			*(char **)(entry + 0xc) = entry;
			*(char **)(entry + 8) = entry;
		}
		else
		{
			*(char **)(entry + 0xc) = head;
			*(char **)(entry + 8) = *(char **)(head + 8);
			*(char **)(*(char **)(head + 8) + 0xc) = entry;
			*(char **)(head + 8) = entry;
		}
		((char **)pool)[kind] = entry;
		if (kind == 5)
		{
			char **bin = (char **)(pool + 0x1fc) + index;
			char *first = *bin;
			if (first)
			{
				*(char **)(page + 0x18) = first;
				*(char **)(page + 0x1c) = *(char **)(first + 0x1c);
				*(char **)(*(char **)(first + 0x1c) + 0x18) = page;
				*(char **)(first + 0x1c) = page;
			}
			else
			{
				*(char **)(page + 0x18) = page;
				*(char **)(page + 0x1c) = page;
			}
			*bin = page;
		}
		if (fresh)
			*(unsigned long *)(pool + 0x34) += fn_00734810(page);
	}
	else
	{
		*(unsigned short *)(page + 0xa) = 0;
		fn_00734160(*(char **)page, page);
		page = 0;
	}
	return page;
}

// HYPOTHESIS: remove the empty region from its live ring, then
// either recycle it as type 6 or release its backing allocation.
// FUNCTION: STARFLEETOP 0x0072fb10
int __fastcall fn_0072fb10(char *page, int release)
{
	unsigned short kind = *(unsigned short *)(page + 0xa) & 7;
	char *entry = *(char **)(page + 4);
	char *pool = *(char **)page;
	if (entry == *(char **)(entry + 8))
		((char **)pool)[kind] = 0;
	else
	{
		*(char **)(*(char **)(entry + 0xc) + 8) = *(char **)(entry + 8);
		*(char **)(*(char **)(entry + 8) + 0xc) = *(char **)(entry + 0xc);
		if (((char **)pool)[kind] == entry)
			((char **)pool)[kind] = *(char **)(entry + 8);
	}
	if (kind == 5)
	{
		if (*(char **)(page + 0x1c) == page)
			((char **)(*(char **)page + 0x1fc))[*(unsigned long *)(page + 0x20)] = 0;
		else
		{
			char **head = (char **)(*(char **)page + 0x1fc) + *(unsigned long *)(page + 0x20);
			if (*head == page)
				*head = *(char **)(page + 0x1c);
			*(char **)(*(char **)(page + 0x18) + 0x1c) = *(char **)(page + 0x1c);
			*(char **)(*(char **)(page + 0x1c) + 0x18) = *(char **)(page + 0x18);
		}
	}
	*(unsigned short *)(page + 8) = 0;
	*(unsigned short *)(page + 0xa) = 0xcad6;
	*(unsigned short *)(entry + 2) = (*(unsigned short *)(entry + 2) & 0xefff) | 0x6000;
	unsigned long size = fn_00734810(page);
	if (kind == 3 && size > 0xfff0)
		goto discard;
	// MATCH-ONLY: the empty branch keeps the discard path last. One joined
	// condition puts it before the path that keeps the region.
	if (*(unsigned long *)(pool + 0x34) - size <= *(unsigned long *)(pool + 0x38))
		;
	else if (release || *(unsigned long *)(pool + 0x48) + size > *(unsigned long *)(pool + 0x44))
		goto discard;
	{
		char *head = *(char **)(pool + 0x18);
		if (!head)
		{
			*(char **)(entry + 0xc) = entry;
			*(char **)(entry + 8) = entry;
			*(char **)(pool + 0x18) = entry;
		}
		else
		{
			*(char **)(entry + 0xc) = head;
			*(char **)(entry + 8) = *(char **)(head + 8);
			*(char **)(*(char **)(head + 8) + 0xc) = entry;
			*(char **)(head + 8) = entry;
		}
		*(unsigned long *)(pool + 0x48) += size;
		return 0;
	}
discard:
	fn_0072f7b0(pool, entry);
	*(unsigned long *)(pool + 0x34) -= size;
	*(unsigned short *)(page + 0xa) = 0;
	if (!release && !*(long *)(pool + 0xc4))
	{
		if (*(char **)(pool + 0xc8))
			fn_00733610(pool);
		*(long *)(pool + 0xc0) = 1;
	}
	fn_00734160(*(char **)page, page);
	return 1;
}

// HYPOTHESIS: the argument in edx supplies the flag at +0x14.
// FUNCTION: STARFLEETOP 0x0072fcb0
unsigned short __fastcall fn_0072fcb0(char *entry, unsigned long flags)
{
	*(unsigned long *)(entry + 0x0c) = 0;
	*(unsigned long *)(entry + 0x10) = 0;
	*(unsigned short *)(entry + 8) = 1;
	entry[0x14] = flags & 2;
	return 0;
}

// HYPOTHESIS: kind 3 holds a single allocation after a 40-byte
// header. On failure the handler can request another allocation.
// FUNCTION: STARFLEETOP 0x0072fcd0
char *__fastcall fn_0072fcd0(char *pool, unsigned long flags, unsigned long size)
{
	size += 0x28;
	char *page;
	while (!(page = fn_0072f7c0(pool, 3, size, flags, 0)))
	{
		int retry = fn_0072f320(pool);
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		unsigned long quantum = g_00c7fe98;
		if (!g_00c7fe98)
			g_00c7fe98 = fn_00732710();
		if (*(unsigned long *)(pool + 0x34) + ((quantum + size - 1) & ~(g_00c7fe98 - 1)) <=
		    *(unsigned long *)(pool + 0x3c) && !retry)
		{
			if (!*(long *)(pool + 0xc4))
			{
				if (*(char **)(pool + 0xc8))
					fn_00733610(pool);
				*(long *)(pool + 0xc0) = 1;
			}
			if (fn_00733b80(pool, 2))
				retry = 1;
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
			if (*(char **)(pool + 0xc8))
				fn_00733610(pool);
		}
		if (!retry)
			return 0;
	}
	return page + 0x28;
}

void __fastcall fn_0072fe80(char *, unsigned short, unsigned long);

// FUNCTION: STARFLEETOP 0x0072fe30
void __fastcall fn_0072fe30(unsigned long address, int *result)
{
	*result = fn_0072fb10((char *)(address & 0xffff0000) + 0x10, 0);
}

// FUNCTION: STARFLEETOP 0x0072fe50
unsigned short __fastcall fn_0072fe50(char *pool, char *page, unsigned long size)
{
	*(char **)(page + 0x0c) = 0;
	*(char **)(page + 0x10) = page + 0x28;
	fn_0072fe80(page, *(unsigned short *)(pool + 0x2c), size);
	return 1;
}

// HYPOTHESIS: the unlinked tail of the page is split into equal blocks.
// Available space is truncated to 16 bits before the signed remainder.
// FUNCTION: STARFLEETOP 0x0072fe80
void __fastcall fn_0072fe80(char *page, unsigned short size, unsigned long bytes)
{
	char *first = *(char **)(page + 0x10);
	bytes += page - first;
	*(char **)(page + 0x0c) = first;
	*(char **)(page + 0x10) = first + ((unsigned short)bytes - (unsigned short)bytes % size);
	char *last = *(char **)(page + 0x10) - size;
	char *block = first;
	while (block < last)
	{
		*(char **)block = block + size;
		block += size;
	}
	*(char **)block = 0;
}

// FUNCTION: STARFLEETOP 0x0072fed0
void __fastcall fn_0072fed0(char *block, int *result)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	if (!*(char **)(page + 0x0c))
		**(unsigned short **)(page + 4) = 1;
	*(char **)block = *(char **)(page + 0x0c);
	*(char **)(page + 0x0c) = block;
	if (!--*(unsigned short *)(page + 8))
		*result = fn_0072fb10(page, 0);
}

// HYPOTHESIS: the two links at offsets 2 and 6 form a circular free list.
// The low two bits of the size word are reserved for flags.
// FUNCTION: STARFLEETOP 0x0072ff10
unsigned short __fastcall fn_0072ff10(char *page, unsigned long size)
{
	char *first = page + 0x26;
	char *last = first + ((page - first + size - 10) & 0xfff8);
	*(unsigned short *)last = 1;
	*(char **)(page + 0x0c) = first;
	*(char **)(last + 2) = *(char **)(last + 6) = last;
	*(char **)(page + 0x10) = last;
	*(unsigned short *)(page + 0x14) = 16;
	if ((page[0x0a] & 7) != 2)
	{
		unsigned short limit = *(unsigned short *)(*(char **)page + 0x2e) >> 2;
		if (limit > 16)
			*(unsigned short *)(page + 0x14) = (limit + 7) & 0xfff8;
	}
	unsigned short available = (unsigned short)(last - first);
	*(unsigned short *)(last - 2) = available;
	*(unsigned short *)first = available | 2;
	*(char **)(first + 6) = last;
	*(char **)(first + 2) = *(char **)(last + 2);
	*(char **)(*(char **)(last + 2) + 6) = first;
	*(char **)(last + 2) = first;
	return *(unsigned short *)first & 0xfffc;
}

// HYPOTHESIS: a region with a 40-byte header. The result is returned in ax.
// FUNCTION: STARFLEETOP 0x0072ff90
unsigned short __fastcall fn_0072ff90(char *region, unsigned long size)
{
	*(char **)(region + 0x10) = region + size;
	*(char **)(region + 0x14) = region + 0x28;
	return 1;
}

// FUNCTION: STARFLEETOP 0x0072ffb0
unsigned short __fastcall fn_0072ffb0(char *page, unsigned long size, unsigned long count)
{
	char *first = page + 0x28;
	unsigned long stride = count * 4;
	*(char **)(page + 0x10) = first + (page - first + size) / stride * stride;
	*(char **)(page + 0x14) = first;
	*(unsigned long *)(page + 0x20) = count;
	*(char **)(page + 0x0c) = 0;
	return 1;
}

char *fn_00733660(char *pool);
char *__fastcall fn_00730540(char *pool, unsigned long flags, unsigned long size);
typedef char *(__fastcall *SmallAllocator)(char *, unsigned long, unsigned long);
extern SmallAllocator g_0088e2ac[];

// HYPOTHESIS: the thresholds at +0x2e and +0x32 select the small,
// medium and single-allocation paths. The small table includes
// 0x007301b0 and 0x00730370 at indices 1 and 2.
// FUNCTION: STARFLEETOP 0x0072fff0
char *__stdcall fn_0072fff0(char *pool, unsigned long size, unsigned long flags)
{
	if (!pool)
		pool = fn_00731380();
	if (*(unsigned short *)(pool + 0x28) != 0xbead)
	{
		fn_00733b80(0, 10);
		return 0;
	}
	if (pool[0x2a] & 2)
		pool = fn_00733660(pool);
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
	char *block;
	if (size <= *(unsigned short *)(pool + 0x2e))
		block = g_0088e2ac[*(long *)(pool + 0x54)](pool, flags, size);
	else if (size <= *(unsigned short *)(pool + 0x32))
		block = fn_00730540(pool, flags & ~2UL, size);
	else
		block = fn_0072fcd0(pool, flags & ~2UL, size);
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
	if (!*(long *)(pool + 0xc4))
	{
		if (*(char **)(pool + 0xc8))
			fn_00733610(pool);
		*(long *)(pool + 0xc0) = 1;
	}
	return block;
}
