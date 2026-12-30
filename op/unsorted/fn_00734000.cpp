// Unit:      unsorted/fn_00734000.cpp
// Functions: 0x00734150 to 0x00734fa0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the first argument of 0x00734160 is an optional pool.
int __fastcall fn_00734160(char *pool, void *memory);

// FUNCTION: STARFLEETOP 0x00734150
int __fastcall fn_00734150(void *memory)
{
	return fn_00734160(0, memory);
}

#include <windows.h>

extern CRITICAL_SECTION g_00c81980;
extern int g_00c7fe54;
int fn_00733340(CRITICAL_SECTION *section, int *initialized);
extern unsigned long g_00c7fe98;
extern unsigned long g_00c7fe8c;
extern unsigned long g_00c7fe90;
extern unsigned long g_0088e7d8;
unsigned long fn_00732710();
int fn_00732500(char *pool, char *start, unsigned long size, unsigned long flags, int trim);
int fn_00734d70(char *pool, char *region, unsigned long size, int track);
void fn_00734c90(char *pool);
char *__fastcall fn_00734820(char *pool, char *start, unsigned long size);
void __fastcall fn_00734940(char *pool, char *node);

static inline unsigned long RegionPageSize()
{
	if (!g_00c7fe98)
		g_00c7fe98 = fn_00732710();
	return g_00c7fe98;
}

static inline char *FreeRegionEntry(char *base)
{
	char *entry = *(char **)base;
	return ((unsigned long)entry & 1) ? 0 : entry;
}

// HYPOTHESIS: return a segment to the pool, coalescing contiguous
// reservations. A marker of 16 identifies a standalone allocation.
// FUNCTION: STARFLEETOP 0x00734160
int __fastcall fn_00734160(char *pool, void *memory)
{
	int result = 1;
	char *node = 0;
	char *region = (char *)memory - 16;
	unsigned long trim = 0;
	if (pool)
		pool = (pool[0x2a] & 0x11) ? *(char **)(pool + 0xd0) : 0;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	unsigned long span = *(unsigned long *)region & ~1UL;
	if (*(unsigned long *)(region + 0xc) == 16)
	{
		result = fn_00732500(pool, region, span, 0x2000, 0);
		if (result)
			g_00c7fe8c -= span;
	}
	else
	{
		unsigned long committed = *(unsigned long *)(region + 8);
		g_00c7fe90 += committed;
		char *next = *(char **)(region + 4) ? 0 : region + span;
		if (*(unsigned long *)(region + 0xc))
		{
			char *prev = region - *(unsigned long *)(region + 0xc);
			node = FreeRegionEntry(prev);
			committed += *(unsigned long *)(prev + 8);
			if (*(unsigned long *)(prev + 8) < *(unsigned long *)(node + 0xc))
				trim = *(unsigned long *)(node + 0xc) + span;
			else
				*(unsigned long *)(prev + 8) += *(unsigned long *)(region + 8);
			*(unsigned long *)(node + 0xc) += span;
			span = *(unsigned long *)(node + 0xc);
			if (*(char **)(region + 4))
			{
				*(char **)(*(char **)node + 4) = *(char **)(region + 4);
				*(char **)(region + 4) = 0;
				char *base = *(char **)node;
				**(char ***)(base + 4) = base;
			}
			region = *(char **)node;
		}
		if (next)
		{
			if (!(*next & 1))
			{
				if (trim)
					trim += *(unsigned long *)(next + 8);
				else if (committed < span)
					trim = span + *(unsigned long *)(next + 8);
				else
					*(unsigned long *)(region + 8) += *(unsigned long *)(next + 8);
				committed += *(unsigned long *)(next + 8);
				if (node)
				{
					unsigned long extra = *(unsigned long *)(FreeRegionEntry(next) + 0xc);
					*(unsigned long *)(node + 0xc) += extra;
					fn_00734940(pool, FreeRegionEntry(next));
				}
				else
				{
					node = FreeRegionEntry(next);
					*(char **)node = region;
					*(unsigned long *)(node + 0xc) += span;
				}
				span = *(unsigned long *)(node + 0xc);
				if (*(char **)(next + 4))
				{
					*(char **)(region + 4) = *(char **)(next + 4);
					*(char **)(next + 4) = 0;
					**(char ***)(region + 4) = region;
				}
				next = *(char **)(region + 4) ? 0 : region + span;
			}
			if (next)
				*(unsigned long *)(next + 0xc) = span;
		}
		if (!node)
			node = fn_00734820(pool, region, span);
		*(char **)region = node;
		if (trim)
		{
			*(unsigned long *)(*(char **)node + 8) = trim;
			if (fn_00734d70(pool, *(char **)node, RegionPageSize(), 0))
			{
				g_00c7fe90 += RegionPageSize() - committed;
				if (trim != committed)
				{
					g_00c7fe8c += trim - RegionPageSize();
					g_00c7fe8c += RegionPageSize() - committed;
				}
			}
		}
		if (g_00c7fe90 > g_0088e7d8)
			fn_00734c90(pool);
	}
	LeaveCriticalSection(&g_00c81980);
	return result;
}

#include <string.h>

int __fastcall fn_007344b0(char *pool, char *block, unsigned long size, unsigned long flags);
char *__fastcall fn_00733e20(char *pool, unsigned long size, unsigned long flags);
unsigned long __fastcall fn_00734810(void *memory);

// HYPOTHESIS: resize in place if possible, otherwise move the preserved prefix.
// FUNCTION: STARFLEETOP 0x00734420
char *__fastcall fn_00734420(char *pool, char *block, unsigned long size, unsigned long flags)
{
	if (pool)
		pool = (pool[0x2a] & 0x11) ? *(char **)(pool + 0xd0) : 0;
	if (fn_007344b0(pool, block, size, flags))
		return block;
	char *result = fn_00733e20(pool, size, flags);
	if (result)
	{
		unsigned long oldSize = fn_00734810(block);
		if (size >= oldSize)
			size = oldSize;
		memcpy(result, block, size);
		fn_00734160(pool, block);
	}
	return result;
}

extern int g_0088e7e4;
char *fn_00733ea0(char *pool, char **list, unsigned long size, unsigned long flags, int extend);
char *fn_00734a20(char *pool, char *start, char *previous, unsigned long size, unsigned long flags);
int fn_00734e10(char *region, unsigned long oldSize, unsigned long newSize, int track);
int fn_00734ee0(char *pool, char *start, unsigned long size, unsigned long *requested, unsigned long flags);

// HYPOTHESIS: resize a segment in place: shrink it and free the tail, commit more of its own
// reservation, or join it with the free region that follows. Flag 0x100 clears the added bytes.
// HYPOTHESIS: not exact: only the order of blocks from 0x00734706 differs. The original puts the
// empty node, the trim and the return before the store of a found node and the test of 0x0088e7e4;
// this source puts them after. With two stores of the empty node (if and else) the order is right,
// but the compiler then keeps a zero in edx for them and for the tests of the link and 0x0088e7e4.
// FUNCTION: STARFLEETOP 0x007344b0
int __fastcall fn_007344b0(char *pool, char *block, unsigned long size, unsigned long flags)
{
	char *region = block - 16;
	unsigned long span = *(unsigned long *)region & ~1UL;
	unsigned long original = size;
	unsigned long committed = *(unsigned long *)(region + 8);
	int result = 0;
	if (pool)
		pool = (pool[0x2a] & 0x11) ? *(char **)(pool + 0xd0) : 0;
	if ((flags & 0x1000) && size > 0xfff0)
		size = 0xfff0;
	size += 16;
	size = (size + (g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) - 1) &
	       ~((g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) - 1);
	unsigned long newSpan = (size + 0xffff) & 0xffff0000;
	if (!fn_00733340(&g_00c81980, &g_00c7fe54))
		return 0;
	if (*(unsigned long *)(region + 0xc) == 16)
	{
		result = fn_00734ee0(pool, region, committed, &size, flags | 0x2000);
		if (result)
		{
			*(unsigned long *)(region + 8) = size;
			*(unsigned long *)region = size | 1;
			size -= 16;
			if ((flags & 0x100) && size > original)
				memset(block + original, 0, size - original);
		}
	}
	else if (size <= committed)
	{
		if (newSpan < span)
		{
			*(unsigned long *)region = newSpan | 1;
			char *tail = region + newSpan;
			if (*(char **)(region + 4))
			{
				*(char **)(tail + 4) = *(char **)(region + 4);
				*(char **)(region + 4) = 0;
				**(char ***)(tail + 4) = tail;
			}
			else
				*(char **)(tail + 4) = 0;
			*(unsigned long *)tail = (span - newSpan) | 1;
			*(unsigned long *)(tail + 8) = committed - newSpan;
			*(long *)(tail + 0xc) = 0;
			fn_00734160(pool, tail + 16);
			*(unsigned long *)(region + 8) = committed = newSpan;
		}
		if (size < committed && !fn_00734d70(pool, region, size, 0))
			size = *(unsigned long *)(region + 8);
		size -= 16;
		if ((flags & 0x100) && size > original)
			memset(block + original, 0, size - original);
		result = 1;
	}
	else
	{
		if (committed < span)
			fn_00734e10(region, *(unsigned long *)(region + 8), size < span ? size : span, 0);
		if (*(unsigned long *)(region + 8) >= size)
			result = 1;
		else if (*(unsigned long *)(region + 8) == span)
		{
			char *base = region;
			char **link = (char **)(base + 4);
			char *node;
			if (!*(char **)(region + 4) && (region += span) != 0)
			{
				if (*(unsigned long *)region & 1)
				{
				none: // MATCH-ONLY: one shared store keeps the zero out of a register.
					node = 0;
					goto trim;
				}
				node = *(char **)region;
			}
			else
			{
				if (!g_0088e7e4)
					goto none;
				node = fn_00734a20(pool, base + span, *link, newSpan - span, 0);
			}
			char *extra;
			if (node && *(unsigned long *)(node + 0xc) >= newSpan - span &&
			    (extra = fn_00733ea0(pool, &node, size - span - 16, flags, 1)) != 0)
			{
				extra -= 16;
				*(unsigned long *)base += *(unsigned long *)extra & ~1UL;
				*(unsigned long *)(base + 8) += *(unsigned long *)(extra + 8);
				if (*(char **)(extra + 4))
				{
					*link = *(char **)(extra + 4);
					*(char **)(extra + 4) = 0;
					**(char ***)link = base;
				}
				if (flags & 0x100)
					memset(extra, 0, 16);
				result = 1;
			}
			else
			{
			trim:
				if (committed < *(unsigned long *)(base + 8))
					fn_00734d70(pool, base, committed, 0);
			}
		}
	}
	LeaveCriticalSection(&g_00c81980);
	return result;
}

// HYPOTHESIS: the allocation size includes a 16-byte header. The pointer arrives in ecx.
// FUNCTION: STARFLEETOP 0x00734810
unsigned long __fastcall fn_00734810(void *memory)
{
	return ((unsigned long *)memory)[-2] - 16;
}

extern char *g_00c7fe88;
extern char *g_0088e7b8;
void __fastcall fn_00734970(char *, char *, char **, char **);

char *__fastcall fn_00734860(char *pool, char *start, unsigned long size, char **list, char **freeList);

// FUNCTION: STARFLEETOP 0x00734820
char *__fastcall fn_00734820(char *pool, char *start, unsigned long size)
{
	if (pool)
		return fn_00734860(pool, start, size, (char **)(pool + 0x78), (char **)(pool + 0x74));
	return fn_00734860(0, start, size, &g_0088e7b8, &g_00c7fe88);
}

int __fastcall fn_00733b80(void *address, int error);
char *fn_007323b0(char *pool, char *start, unsigned long size, unsigned long *actual, unsigned long flags);

// HYPOTHESIS: a 64K allocation supplies 16-byte list nodes. With no
// destination list all its nodes are returned to the free chain.
// FUNCTION: STARFLEETOP 0x00734860
char *__fastcall fn_00734860(char *pool, char *start, unsigned long size, char **list, char **freeList)
{
	char *node = *freeList;
	if (node)
	{
		if (!list)
			return node;
		*freeList = *(char **)(node + 4);
	}
	else
	{
		unsigned long bytes = 0x10000;
		node = fn_007323b0(pool, 0, 0x10000, &bytes, 0);
		if (!node)
		{
			fn_00733b80(0, 2);
			return 0;
		}
		g_00c7fe8c += bytes;
		node = (char *)(((unsigned long)node + 15) & ~15UL);
		char *(*next)[4] = (char *(*)[4])node;
		char *last = node + (bytes & ~15UL) - 16;
		if (list)
			++next;
		char *head = 0;
		do
		{
			(*next)[1] = head;
			head = (char *)next;
		} while ((char *)next++ < last);
		*freeList = head;
	}
	if (list)
	{
		char *after = *(char **)(*list + 8);
		*(unsigned long *)(node + 0x0c) = size;
		*(char **)node = start;
		while (*(char **)after > start)
			after = *(char **)(after + 8);
		*(char **)(node + 8) = after;
		*(char **)(node + 4) = *(char **)(after + 4);
		*(char **)(*(char **)(after + 4) + 8) = node;
		*(char **)(after + 4) = node;
	}
	return node;
}

// FUNCTION: STARFLEETOP 0x00734940
void __fastcall fn_00734940(char *pool, char *node)
{
	if (pool)
		fn_00734970(pool, node, (char **)(pool + 0x78), (char **)(pool + 0x74));
	else
		fn_00734970(0, node, &g_0088e7b8, &g_00c7fe88);
}

// HYPOTHESIS: next and previous links at +4 and +8. Only the second
// register argument and the second stack argument are read.
// FUNCTION: STARFLEETOP 0x00734970
void __fastcall fn_00734970(char *, char *node, char **, char **head)
{
	*(char **)(*(char **)(node + 8) + 4) = *(char **)(node + 4);
	*(char **)(*(char **)(node + 4) + 8) = *(char **)(node + 8);
	*(char **)(node + 4) = *head;
	*head = node;
}

// HYPOTHESIS: the pool proper follows the region's 16-byte header. It holds its
// first region's entry, the free chain and two list heads with their sentinels.
// FUNCTION: STARFLEETOP 0x00734990
void fn_00734990(char *pool, unsigned long reserved, unsigned long committed)
{
	char *heap = pool + 16;
	*(unsigned long *)pool = committed | 1;
	*(char **)(pool + 4) = 0;
	*(unsigned long *)(pool + 8) = committed;
	*(unsigned long *)(pool + 0x0c) = 0;
	*(char **)(heap + 0x68) = pool;
	*(unsigned long *)(heap + 0x6c) = reserved - 16;
	*(unsigned long *)(heap + 0x70) = committed - 16;
	*(char **)(heap + 0x74) = 0;
	*(char **)(heap + 0x78) = heap + 0x7c;
	*(unsigned long *)(heap + 0x88) = 0;
	*(char **)(heap + 0x7c) = 0;
	*(char **)(heap + 0x80) = *(char **)(heap + 0x84) = heap + 0x7c;
	*(char **)(heap + 0x8c) = heap + 0x90;
	*(unsigned long *)(*(char **)(heap + 0x8c) + 0x0c) = 0;
	**(char ***)(heap + 0x8c) = 0;
	*(char **)(*(char **)(heap + 0x8c) + 4) = *(char **)(heap + 0x8c);
	*(char **)(*(char **)(heap + 0x8c) + 8) = *(char **)(heap + 0x8c);
}

extern char *g_0088e7d0;

extern unsigned long g_0088e7d4;
extern unsigned long g_0088e7dc;
extern int g_0088e7e4;
char *__fastcall fn_00734c50(char *pool, char *start, unsigned long size);
int fn_00734e10(char *region, unsigned long oldSize, unsigned long newSize, int track);

static inline unsigned long RegionSpan(char *base)
{
	unsigned long value = *(unsigned long *)base;
	return (value & 1) ? value & ~1UL : *(unsigned long *)(value + 0xc);
}

// HYPOTHESIS: a set low bit stores the size directly instead of a
// descriptor. Extend the last reservation or link a new one at the end.
// HYPOTHESIS: not exact: only the head of the loop differs, 0x00734ac2 to 0x00734ade and the size
// after it. The original tests the start once and keeps the branches for a given start and for no
// previous entry behind the loop's last jump; this source tests it twice, with those branches in line.
// FUNCTION: STARFLEETOP 0x00734a20
char *fn_00734a20(char *pool, char *start, char *previous, unsigned long size, unsigned long flags)
{
	unsigned long need = (size + 0xffff) & 0xffff0000;
	char **head, **freeList;
	if (pool)
	{
		head = (char **)(pool + 0x8c);
		freeList = (char **)(pool + 0x74);
	}
	else
	{
		if (!(flags & 0x80) && g_00c7fe8c + need > g_0088e7dc && !fn_00733b80(0, 19))
			return 0;
		head = &g_0088e7d0;
		freeList = &g_00c7fe88;
	}
	if (!start && !fn_00734860(pool, 0, need, 0, freeList))
		return 0;
	if (g_0088e7e4)
	{
		if (!previous)
			previous = *(char **)(*head + 4);
		if (previous == *head)
			previous = 0;
	}
	char *region;
	for (;;)
	{
		char *address = start;
		if (!address)
			address = previous ? *(char **)previous + RegionSpan(*(char **)previous) : 0;
		size = need;
		if (!start && need <= g_0088e7d4)
			size = g_0088e7d4;
		region = fn_007323b0(pool, address, need, &size, flags);
		if (region)
			break;
		if (start)
			return 0;
		if (previous)
		{
			previous = *(char **)(previous + 4);
			if (previous == *head)
				previous = 0;
		}
		if (!address)
			return 0;
	}
	region = (char *)(((unsigned long)region + 0xffff) & 0xffff0000);
	need = size & 0xffff0000;
	if (previous)
	{
		if (!(**(char **)previous & 1))
		{
			char *base = *(char **)previous;
			char *node = FreeRegionEntry(base);
			unsigned long current = *(unsigned long *)(base + 8);
			unsigned long reserved = *(unsigned long *)(node + 0xc);
			if (current < reserved && !fn_00734e10(base, current, reserved, 1))
				base = 0;
			if (base == *(char **)previous)
			{
				region = base;
				*(unsigned long *)(node + 0xc) += need;
				*(unsigned long *)(region + 8) += need;
			}
		}
		if (region != *(char **)previous)
		{
			char *node = fn_00734820(pool, region, need);
			*(char **)region = node;
			*(long *)(region + 0xc) = 0;
			*(unsigned long *)(region + 8) = *(unsigned long *)(node + 0xc);
			*(char **)(region + 4) = *(char **)(*(char **)previous + 4);
			*(char **)(*(char **)previous + 4) = 0;
			**(char ***)(region + 4) = region;
		}
		*(unsigned long *)(previous + 0xc) += need;
	}
	else
	{
		char *node = fn_00734820(pool, region, need);
		*(char **)region = node;
		*(char **)(region + 4) = fn_00734c50(pool, region, need);
		*(unsigned long *)(region + 8) = *(unsigned long *)(node + 0xc);
		*(long *)(region + 0xc) = 0;
	}
	g_00c7fe90 += need;
	g_00c7fe8c += need;
	return FreeRegionEntry(region);
}

// FUNCTION: STARFLEETOP 0x00734c50
char *__fastcall fn_00734c50(char *pool, char *start, unsigned long size)
{
	if (pool)
		return fn_00734860(pool, start, size, (char **)(pool + 0x8c), (char **)(pool + 0x74));
	return fn_00734860(0, start, size, &g_0088e7d0, &g_00c7fe88);
}


// HYPOTHESIS: first try the unpooled chain, then the pool's list,
// stopping once the tracked number of bytes reaches its target.
// FUNCTION: STARFLEETOP 0x00734c90
void fn_00734c90(char *pool)
{
	char *head = pool ? *(char **)(pool + 0x78) : g_0088e7b8;
	char *node = head;
	if (!pool)
	{
		char *entry = *(char **)(g_0088e7d0 + 8);
		do
		{
			char *next = *(char **)(entry + 8);
			if (*(char **)entry && !(**(char **)entry & 1))
			{
				if (!g_00c7fe98)
					g_00c7fe98 = fn_00732710();
				fn_00734d70(0, *(char **)entry, g_00c7fe98, 1);
			}
			entry = next;
		} while (entry != g_0088e7d0 && g_00c7fe90 > g_0088e7d8);
	}
	do
	{
		char *next = *(char **)(node + 8);
		if (*(char **)node)
		{
			if (!g_00c7fe98)
				g_00c7fe98 = fn_00732710();
			if (*(unsigned long *)(*(char **)node + 8) > g_00c7fe98)
			{
				if (!g_00c7fe98)
					g_00c7fe98 = fn_00732710();
				fn_00734d70(pool, *(char **)node, g_00c7fe98, 1);
			}
		}
		if (g_00c7fe90 <= g_0088e7d8)
			break;
		node = next;
	} while (node != head);
}

int fn_007325c0(char *start, unsigned long size);
void fn_00734e70(char *pool, char *node);

// Trims an unpooled region, accounting for both counters when tracked.
// FUNCTION: STARFLEETOP 0x00734d70
int fn_00734d70(char *pool, char *region, unsigned long size, int track)
{
	if (pool)
		return 0;
	if (*(unsigned long *)(region + 8) > (g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) &&
	    !fn_007325c0(region + size, *(unsigned long *)(region + 8) - size))
		return 0;
	if (track)
		g_00c7fe90 += size - *(unsigned long *)(region + 8);
	g_00c7fe8c += size - *(unsigned long *)(region + 8);
	*(unsigned long *)(region + 8) = size;
	if (*(char **)(region + 4) && !(*(unsigned long *)region & 1))
		fn_00734e70(0, *(char **)region);
	return 1;
}

char *fn_00732530(char *start, unsigned long size);

// FUNCTION: STARFLEETOP 0x00734e10
int fn_00734e10(char *region, unsigned long oldSize, unsigned long newSize, int track)
{
	if (fn_00732530(region + oldSize, newSize - oldSize))
	{
		if (track)
			g_00c7fe90 += newSize - oldSize;
		g_00c7fe8c += newSize - oldSize;
		*(unsigned long *)(region + 8) = newSize;
		return 1;
	}
	return 0;
}

int fn_00732650(char *start, unsigned long size, int trim, unsigned long *released);

// FUNCTION: STARFLEETOP 0x00734e70
void fn_00734e70(char *pool, char *node)
{
	unsigned long released = 0;
	if (!pool)
	{
		if (*(unsigned long *)(node + 0x0c) > 0x10000)
			fn_00732650(*(char **)node + 0x10000, *(unsigned long *)(node + 0x0c) - 0x10000, 1, &released);
		if (released == *(unsigned long *)(node + 0x0c))
			fn_00734940(0, node);
		else
		{
			*(unsigned long *)(node + 0x0c) -= released;
			*(unsigned long *)(*(char **)(*(char **)node + 4) + 0x0c) -= released;
		}
	}
}


// The requested length may change while extending the committed range.
// FUNCTION: STARFLEETOP 0x00734ee0
int fn_00734ee0(char *pool, char *start, unsigned long size, unsigned long *requested, unsigned long flags)
{
	if (*requested <= size)
	{
		if (*requested >= size)
			return 1;
		if (fn_00732500(pool, start + *requested, size - *requested, flags, 1))
		{
			g_00c7fe8c += *requested - size;
			return 1;
		}
	}
	else
	{
		unsigned long extra = *requested - size;
		if (((flags & 0x80) || g_00c7fe8c + extra <= g_0088e7dc || fn_00733b80(0, 19)) &&
		    fn_007323b0(pool, start + size, extra, &extra, flags))
		{
			*requested = size + extra;
			g_00c7fe8c += extra;
			return 1;
		}
	}
	return 0;
}

int fn_00732ce0(char *pool, unsigned long flags, LPSECURITY_ATTRIBUTES security);

// HYPOTHESIS: the first extent contains the 16-byte header and leaves
// room for at least one aligned 64K region.
// FUNCTION: STARFLEETOP 0x00734fa0
char *__fastcall fn_00734fa0(unsigned long size, unsigned long available, unsigned long flags,
                    char *start, LPSECURITY_ATTRIBUTES security)
{
	if (flags & 0x4000)
		return fn_00733e20(start, size, flags);
	if ((flags & 0x1000) && size > 0xfff0)
		size = 0xfff0;
	size += 16;
	if ((unsigned long)start & (RegionPageSize() - 1))
	{
		if (available < 0x10000)
			return 0;
		unsigned long extent = RegionPageSize();
		available -= extent - ((unsigned long)start & (RegionPageSize() - 1));
		unsigned long align = RegionPageSize();
		start = (char *)((align + (unsigned long)start - 1) & ~(RegionPageSize() - 1));
	}
	unsigned long offset = (unsigned long)start & 0xffff;
	if (offset && size <= 0x10000 - offset)
		size = 0x10000 - offset;
	else
		size = (size + 0xffff) & 0xffff0000;
	if (available < size + 0x10000)
		return 0;
	available = (available - size) & 0xffff0000;
	unsigned long rest = available;
	available += size;
	if (available < rest)
		return 0;
	if (!(flags & 0x20))
	{
		if (!fn_00733340(&g_00c81980, &g_00c7fe54))
			return 0;
		char *memory = fn_007323b0(start, start, size, &size, 0);
		LeaveCriticalSection(&g_00c81980);
		if (!memory)
			return 0;
		start = memory;
	}
	if (flags & 0x100)
		memset(start, 0, size);
	fn_00734990(start, available, size);
	if ((flags & 1) && !fn_00732ce0(start + 16, flags, security))
		return 0;
	return start + 16;
}
