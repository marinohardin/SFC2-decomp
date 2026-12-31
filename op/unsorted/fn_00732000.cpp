// Unit:      unsorted/fn_00732000.cpp
// Functions: 0x00732060 to 0x00732fa0, 29 in op/UNITS.tsv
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

// HYPOTHESIS: the type and name of this cached system page size.
extern unsigned long g_00c7fe50;

int __fastcall fn_00731c80(char *region, char *pool, char *block);
int __fastcall fn_00733b80(void *address, int error);

// HYPOTHESIS: the sentinel has only its low bit set. The remaining
// entries have a nonzero extent and the second bit set.
// FUNCTION: STARFLEETOP 0x00732060
int __fastcall fn_00732060(char *region)
{
	char *head = *(char **)(region + 0x10);
	char *block = head;
	char *fast = head;
	char *slow = head;
	int found = 0;
	do
	{
		if (*(char **)(*(char **)(block + 2) + 6) != block ||
		    *(char **)(*(char **)(block + 6) + 2) != block)
			break;
		unsigned short tag = *(unsigned short *)block;
		if (block == head)
		{
			if ((tag & 0xfffc) || !(tag & 1))
				break;
		}
		else if ((tag & 1) || !(tag & 2) || !(tag & 0xfffc))
			break;
		if (fast != head && (fast = *(char **)(fast + 2)) != head)
		{
			fast = *(char **)(fast + 2);
			slow = *(char **)(slow + 2);
			if (fast == slow)
				break;
		}
		if (block == *(char **)(region + 0x0c))
			found = 1;
		block = *(char **)(block + 2);
		if (block == head)
			goto complete;
	} while (1);
invalid:
	fn_00733b80(*(char **)region, 12);
	return 0;
complete:
	if (!found)
		goto invalid;
	return 1;
}

// FUNCTION: STARFLEETOP 0x00732110
int __fastcall fn_00732110(char *region)
{
	char *head = *(char **)(region + 0x0c);
	if (head && *(char **)head && fn_00731c80(region, *(char **)region, *(char **)head) == -1)
	{
		fn_00733b80(*(char **)region, 12);
		return 0;
	}
	return 1;
}

extern int g_00c7fe7c;
void fn_00733550();    // HYPOTHESIS: folded no-argument yield, Sleep(0).
void fn_00733610(char *pool);
int __fastcall fn_007332b0(char *pool);
void __fastcall fn_007332e0(char *pool);
int __fastcall fn_00732740(char *start, unsigned long size, unsigned long flags);
int __fastcall fn_00731a00(char *pool, char *block);

// HYPOTHESIS: validate the block and its containing region before taking
// the owning pool lock. A deleted block returns -1, a bad address 0.
// FUNCTION: STARFLEETOP 0x00732150
int __stdcall fn_00732150(char *expected, char *block)
{
	int result = 1;
	if (!fn_00732740(block, 8, 0x202))
	{
		fn_00733b80(0, 14);
		return 0;
	}
	char *base = (char *)((unsigned long)block & 0xffff0000);
	if ((*(unsigned short *)(base + 0x1a) & 0xfff8) != 0xcad0)
	{
		fn_00733b80(block, 14);
		return 0;
	}
	char *region = base + 0x10;
	if (!fn_00732740(region, 0x24, 0x1002))
		return 0;
	unsigned short tag = *(unsigned short *)(region + 0xa);
	if ((tag & 0xfff8) != 0xcad0 || (tag & 7) >= 7)
		return 0;
	if (expected && *(char **)(expected + 0xd0) != *(char **)(*(char **)region + 0xd0))
		return 0;
	char *pool = *(char **)region;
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
	switch (region[0xa] & 7)
	{
	case 4:
		if (!fn_00731a00(pool, block))
			result = -1;
		break;
	case 0:
	case 2:
		if (!(block[-2] & 1))
			result = -1;
		break;
	case 1:
	case 5:
		if (!fn_00731c80(region, pool, block))
			result = -1;
		break;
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
	return result;
}

// HYPOTHESIS: __fastcall free functions; the argument arrives in ecx.
// FUNCTION: STARFLEETOP 0x00732370
void* __fastcall fn_00732370(unsigned long size)
{
	return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, size);
}

// FUNCTION: STARFLEETOP 0x00732390
void __fastcall fn_00732390(void* memory)
{
	HeapFree(GetProcessHeap(), 0, memory);
}

// HYPOTHESIS: pool+0x6c is the reserved extent, +0x70 the part in
// use. Without a pool, retry a failed reservation at half the size.
// FUNCTION: STARFLEETOP 0x007323b0
char *fn_007323b0(char *pool, char *start, unsigned long size, unsigned long *actual, unsigned long flags)
{
	char *region;
	if (pool)
	{
		if (pool == start)
			return (char *)VirtualAlloc(start, *actual, MEM_COMMIT, PAGE_READWRITE);
		unsigned long remaining = *(unsigned long *)(pool + 0x6c) - *(unsigned long *)(pool + 0x70);
		if (remaining < size)
			return 0;
		*actual = (*actual + 0xffff) & 0xffff0000;
		if (remaining < *actual)
			*actual = remaining;
		region = pool + *(unsigned long *)(pool + 0x70);
		if (!(pool[0x2a] & 0x20))
			region = (char *)VirtualAlloc(region, *actual, MEM_COMMIT, PAGE_READWRITE);
		if (region)
		{
			if (pool[0x2a] & 4)
				VirtualLock(region, *actual);
			*(unsigned long *)(pool + 0x70) += *actual;
		}
	}
	else
	{
		unsigned long amount = *actual;
		unsigned long mode = MEM_RESERVE | MEM_COMMIT;
		if (start)
		{
			MEMORY_BASIC_INFORMATION info;
			VirtualQuery(start, &info, sizeof(info));
			if (info.State != MEM_FREE || info.RegionSize < size)
				return 0;
			if (info.RegionSize < *actual)
				amount = info.RegionSize;
		}
		else if (flags & 0x2000)
			mode |= 0x100000;
		do
		{
			region = (char *)VirtualAlloc(start, amount, mode, PAGE_READWRITE);
		} while (!region && (amount >>= 1) >= size);
		if (region)
			*actual = amount;
	}
	if (region && (flags & 4))
		VirtualLock(region, *actual);
	return region;
}

int fn_007325c0(char *start, unsigned long size);
int fn_00732650(char *start, unsigned long size, int trim, unsigned long *released);

// HYPOTHESIS: the pool and mode arguments are unused in this version.
// FUNCTION: STARFLEETOP 0x00732500
int fn_00732500(char *, char *start, unsigned long size, unsigned long, int trim)
{
	if (!fn_007325c0(start, size))
		return 0;
	return fn_00732650(start, size, trim, 0);
}

// FUNCTION: STARFLEETOP 0x00732530
char *fn_00732530(char *start, unsigned long size)
{
	char *current = start;
	if (!VirtualAlloc(current, size, MEM_COMMIT, PAGE_READWRITE))
	{
		do
		{
			MEMORY_BASIC_INFORMATION info;
			VirtualQuery(current, &info, sizeof(info));
			unsigned long bytes = min(size, info.RegionSize + ((char *)info.BaseAddress - current));
			if (info.State != MEM_COMMIT)
			{
				if (info.State == MEM_FREE || !VirtualAlloc(current, bytes, MEM_COMMIT, PAGE_READWRITE))
					return 0;
			}
			current += bytes;
			size -= bytes;
		} while (size);
	}
	return start;
}

// FUNCTION: STARFLEETOP 0x007325c0
int fn_007325c0(char *start, unsigned long size)
{
	if (!VirtualFree(start, size, MEM_DECOMMIT))
	{
		do
		{
			MEMORY_BASIC_INFORMATION info;
			VirtualQuery(start, &info, sizeof(info));
			unsigned long bytes = min(size, info.RegionSize + ((char *)info.BaseAddress - start));
			if (info.State != MEM_RESERVE)
			{
				if (info.State == MEM_FREE || !VirtualFree(start, bytes, MEM_DECOMMIT))
					return 0;
			}
			start += bytes;
			size -= bytes;
		} while (size);
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x00732650
int fn_00732650(char *start, unsigned long size, int trim, unsigned long *released)
{
	do
	{
		MEMORY_BASIC_INFORMATION info;
		VirtualQuery(start, &info, sizeof(info));
		if (trim && info.State == MEM_COMMIT)
		{
			if (info.AllocationBase == start)
			{
				VirtualFree(start, info.RegionSize, MEM_DECOMMIT);
				trim = 0;
				continue;
			}
		}
		else
		{
			if (info.State != MEM_RESERVE || info.BaseAddress != start)
				return 0;
			if (trim && info.AllocationBase != start)
				trim = 0;
			else
			{
				if (info.AllocationBase != start || !VirtualFree(start, 0, MEM_RELEASE))
					return 0;
				if (released)
					*released += info.RegionSize;
			}
		}
		start += info.RegionSize;
		size -= size < info.RegionSize ? size : info.RegionSize;
	} while (size);
	return 1;
}

// FUNCTION: STARFLEETOP 0x00732710
unsigned long fn_00732710()
{
	if (g_00c7fe50 == 0)
	{
		SYSTEM_INFO info;
		GetSystemInfo(&info);
		g_00c7fe50 = info.dwPageSize;
	}
	return g_00c7fe50;
}

// HYPOTHESIS: the name of this cached allocation unit.
extern unsigned long g_00c7fe98;

// HYPOTHESIS: reads one byte of every page of the range; a fault gives 0. The third argument is
// not used in this build. Not exact: at 0x007327bd the original computes the mask before the sum,
// this source the sum first. The analysis also ends the function at its jump over the __except
// filter and handler (0x007327db, 0x007327e1) to 0x007327eb, so the rest is not compared.
// FUNCTION: STARFLEETOP 0x00732740
int __fastcall fn_00732740(char *start, unsigned long size, unsigned long flags)
{
	int readable = 1;
	char *current = start;
	long amount = size;
	if ((unsigned long)start < 0x10000)
		return 0;
	__try
	{
		do
		{
			volatile char probe = *current;
			char *next = (char *)((unsigned long)(current + (g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710()))) &
			                      ~((g_00c7fe98 ? g_00c7fe98 : (g_00c7fe98 = fn_00732710())) - 1));
			amount -= next - current;
			current = next;
		} while (amount > 0);
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		readable = 0;
	}
	return readable;
}

// HYPOTHESIS: __fastcall, the parameter type and the int result.
// FUNCTION: STARFLEETOP 0x00732810
int __fastcall fn_00732810(FARPROC proc)
{
	if ((unsigned long)proc < 0x10000)
	{
		return FALSE;
	}
	return !IsBadCodePtr(proc);
}

// HYPOTHESIS: __fastcall from its call in 0x00732ad0, which sets ecx to the name and edx to the pool.
int __fastcall fn_00732f60(const char *name, char *pool, unsigned long count, DWORD *ids);

char *__fastcall fn_00732fa0(char *pool, unsigned long value);
int __fastcall fn_007331d0(char *pool, LPSECURITY_ATTRIBUTES security);

// HYPOTHESIS: a __fastcall free function on the record; only ecx is evident at the call.
void __fastcall fn_007330b0(char* record);
int fn_00733560();
char *__fastcall fn_00732d30(char *start, unsigned long size, unsigned long count, DWORD *ids);
void fn_00734990(char *pool, unsigned long reserved, unsigned long committed);

char* fn_00733170();
int __fastcall fn_00732a40(char *pool, int mode);

// HYPOTHESIS: attaches to a shared pool, by its address or by its mapping's name. The shared
// header keeps the size and address of the mapping at +0x7c and +0x78 of the view, and the pool
// follows 16 bytes in. The meaning of the third argument is not recovered.
// MATCH-ONLY: 0x00733170 takes the pool in ecx; its declaration, which the exact callers below
// share, has no parameter, so the calls here cast it.
// HYPOTHESIS: not recorded exact because the analysis counts the __except filter and handler
// (0x007328d3, 0x007328d9) apart and so ends the function 37 bytes early, at 0x00732a0c; every
// instruction before that agrees, and the two epilogues after it are not compared.
// FUNCTION: STARFLEETOP 0x00732830
char *__fastcall fn_00732830(char *pool, const char *name, int param_3, int *existed)
{
	typedef char *(__fastcall *Find)(char *);
	HANDLE mapping = 0;
	char *record = 0;
	if (param_3)
		return pool;
	if (!pool || !(record = ((Find)fn_00733170)(pool)))
	{
		if (!name)
		{
			if (!pool)
				return 0;
			__try
			{
				if (!fn_00732740(pool, 0x5fc, 0x102) ||
				    *(unsigned short *)(pool + 0x28) != 0xbead || !(pool[0x2a] & 0x10))
					return 0;
			}
			__except (EXCEPTION_EXECUTE_HANDLER)
			{
				return 0;
			}
		}
		else
		{
			mapping = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name);
			if (!mapping)
				return 0;
			char *view = (char *)MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, 0x10000);
			if (!view)
				goto failed;
			void *address;
			unsigned long size;
			size = *(unsigned long *)(view + 0x7c);
			address = *(void **)(view + 0x78);
			pool = view + 16;
			UnmapViewOfFile(view);
			record = ((Find)fn_00733170)(pool);
			if (record)
			{
				CloseHandle(mapping);
				mapping = *(HANDLE *)(record + 8);
			}
			else
			{
				view = (char *)MapViewOfFileEx(mapping, FILE_MAP_ALL_ACCESS, 0, 0, size, address);
				if (!view)
					goto failed;
				pool = view + 16;
			}
		}
	}
	if (!record && !(record = ((Find)fn_00733170)(pool)))
	{
		record = fn_00732fa0(pool, (unsigned long)mapping);
		if (!record)
			goto failed;
		if (existed)
			*existed = 0;
	}
	else if (existed)
		*existed = 1;
	if (!*(HANDLE *)(record + 0x0c) && (pool[0x2a] & 2))
	{
		*(HANDLE *)(record + 0x0c) = OpenMutexA(MUTEX_ALL_ACCESS, FALSE, pool + 0x5c);
		if (!*(HANDLE *)(record + 0x0c))
			goto failed;
	}
	return pool;
failed:
	if (pool)
		fn_00732a40(pool, 0);
	if (mapping && !record)
		CloseHandle(mapping);
	return 0;
}

void __fastcall fn_00735af0(char *pool);

// HYPOTHESIS: releases a shared pool's mutex, memory and mapping. The second argument, which the
// callers pass as 0, is not used in this build.
// MATCH-ONLY: the cast of 0x00733170 is the one 0x00732830 needs.
// FUNCTION: STARFLEETOP 0x00732a40
int __fastcall fn_00732a40(char *pool, int mode)
{
	typedef char *(__fastcall *Find)(char *);
	char *record = ((Find)fn_00733170)(pool);
	HANDLE mapping = 0;
	if (record)
	{
		if (*(HANDLE *)(record + 0x0c))
		{
			ReleaseMutex(*(HANDLE *)(record + 0x0c));
			CloseHandle(*(HANDLE *)(record + 0x0c));
		}
		mapping = *(HANDLE *)(record + 8);
	}
	if (fn_00732740(pool, 0x5fc, 0x102) && *(unsigned short *)(pool + 0x28) == 0xbead)
	{
		fn_00735af0(pool);
		unsigned short flags = *(unsigned short *)(pool + 0x2a);
		if (flags & 0x10)
		{
			if (!(flags & 1))
				VirtualFree(*(void **)(pool + 0x68), *(unsigned long *)(pool + 0x6c), MEM_DECOMMIT);
		}
		else
			UnmapViewOfFile(*(void **)(pool + 0x68));
	}
	if (mapping)
		CloseHandle(mapping);
	return 0;
}

// HYPOTHESIS: the named pool is distinct from any existing mapping.
// The callback at 0x00732f60 ignores its inputs and returns 1 in this
// build. Its caller also sets edx to the pool before the call.
// FUNCTION: STARFLEETOP 0x00732ad0
char *__fastcall fn_00732ad0(unsigned long initial, unsigned long size, unsigned long flags,
                    char *start, unsigned long count, DWORD *ids,
                    LPSECURITY_ATTRIBUTES security, const char *name)
{
	char *record = 0;
	char *previous = 0;
	if (!name)
		return 0;
	initial += 16;
	if ((flags & 0x1000) && initial > 0xfff0)
		initial = 0xfff0;
	size = (size + 0xffff) & 0xffff0000;
	initial = (initial + 0xffff) & 0xffff0000;
	if (size <= 0x40000)
		size = 0x40000;
	HANDLE mapping = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name);
	if (mapping)
	{
		CloseHandle(mapping);
		return 0;
	}
	mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, security, SEC_RESERVE | PAGE_READWRITE, 0, size, name);
	if (!mapping)
		return 0;
	char *address = fn_00732d30(start, size, count, ids);
	// The original starts with ids here too: a failed first search would unmap it.
	char *view = (char *)ids;
	while (address && address != previous)
	{
		view = (char *)MapViewOfFileEx(mapping, FILE_MAP_ALL_ACCESS, 0, 0, size, address);
		if (!view || !VirtualAlloc(view, initial, MEM_COMMIT, PAGE_READWRITE))
			break;
		if (flags & 4)
			VirtualLock(view, initial);
		char *pool = view + 16;
		record = fn_00732fa0(pool, (unsigned long)mapping);
		if (!record || !fn_007331d0(pool, security))
			break;
		if (!fn_00733560() || !count ||
		    fn_00732f60(name, pool, count, ids))
		{
			fn_00734990(view, size, initial);
			return pool;
		}
		if (*(HANDLE *)(record + 0xc))
			CloseHandle(*(HANDLE *)(record + 0xc));
		fn_007330b0(record);
		ZeroMemory(view + 0x68, 16);
		UnmapViewOfFile(view);
		record = 0;
		previous = view;
		view = 0;
		address = fn_00732d30(0, size, count, ids);
	}
	if (record)
	{
		if (*(HANDLE *)(record + 0xc))
			CloseHandle(*(HANDLE *)(record + 0xc));
		fn_007330b0(record);
	}
	if (view)
		UnmapViewOfFile(view);
	CloseHandle(mapping);
	return 0;
}

// HYPOTHESIS: a set bit requests a named mutex for this record.
// FUNCTION: STARFLEETOP 0x00732ce0
int fn_00732ce0(char *pool, unsigned long flags, LPSECURITY_ATTRIBUTES security)
{
	char *record = fn_00732fa0(pool, 0);
	if (!record)
		return 0;
	if ((flags & 2) && !fn_007331d0(pool, security))
	{
		if (*(HANDLE *)(record + 0x0c))
			CloseHandle(*(HANDLE *)(record + 0x0c));
		fn_007330b0(record);
		return 0;
	}
	return 1;
}

#include <stdlib.h>

char *__fastcall fn_00732ef0(HANDLE process, char *start, unsigned long size, char *limit, unsigned long *found);

// HYPOTHESIS: find a region usable by all participants in a shared pool.
// 0x007385eb has the VC6 rand multiplier, additive constant and mask.
// FUNCTION: STARFLEETOP 0x00732d30
char *__fastcall fn_00732d30(char *start, unsigned long size, unsigned long count, DWORD *ids)
{
	char *result = 0;
	if (!fn_00733560())
		count = 0;
	++count;
	HANDLE *processes = (HANDLE *)fn_00732370(count * sizeof(HANDLE));
	if (!processes)
		return 0;

	processes[0] = GetCurrentProcess();
	char *low, *high;
	unsigned long i;
	for (i = count - 1; i; --i)
	{
		processes[i] = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, ids[i - 1]);
		if (!processes[i])
			goto cleanup;
	}
	if (fn_00733560())
	{
		SYSTEM_INFO info;
		GetSystemInfo(&info);
		low = (char *)info.lpMinimumApplicationAddress;
		high = (char *)info.lpMaximumApplicationAddress;
	}
	else
	{
		low = (char *)0x80000000;
		high = (char *)0xbfffffff;
	}
	if (!start)
	{
		unsigned long half = (high - low) / 2;
		start = (rand() * rand()) % half + half + low;
	}
	start = (char *)((unsigned long)start & 0xffff0000);
	{
		char *first = start;
		char *cursor = first;
		do
		{
			unsigned long span = high - cursor;
			HANDLE *process = processes;
			unsigned long left = count;
			unsigned long found;
			char *address;
			do
			{
				address = fn_00732ef0(*process++, cursor, size, high, &found);
				if (address)
				{
					span += cursor - address;
					cursor = address;
					if (span >= found)
						span = found;
				}
			} while (address && span >= size && --left);
			if (address && span >= size)
				result = address;
			cursor += span;
			if (cursor >= high && first != low)
			{
				high = first;
				first = low;
				cursor = low;
			}
		} while (!result && cursor < high);
	}
cleanup:
	for (i = count - 1; i && processes[i]; --i)
		CloseHandle(processes[i]);
	fn_00732390(processes);
	return result;
}

// HYPOTHESIS: start, limit and result are process addresses.
// The API reports region lengths in bytes on this 32-bit target.
// FUNCTION: STARFLEETOP 0x00732ef0
char *__fastcall fn_00732ef0(HANDLE process, char *start, unsigned long size, char *limit, unsigned long *found)
{
	MEMORY_BASIC_INFORMATION info;
	while (start < limit)
	{
		VirtualQueryEx(process, start, &info, sizeof(info));
		if (info.State == MEM_FREE && info.RegionSize >= size)
		{
			*found = info.RegionSize;
			return start;
		}
		start += (info.RegionSize + 0xffff) & 0xffff0000;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00732f60
int __fastcall fn_00732f60(const char *name, char *pool, unsigned long count, DWORD *ids)
{
	return 1;
}

// HYPOTHESIS: the callee returns a pointer to a record; its type is unknown.
char* __fastcall fn_00733170(char* pool);

// FUNCTION: STARFLEETOP 0x00732f70
char* __fastcall fn_00732f70(char* pool)
{
	return fn_00733170(pool) + 4;
}

// FUNCTION: STARFLEETOP 0x00732f80
void __fastcall fn_00732f80(char* pool)
{
	char* record = fn_00733170(pool);
	if (record != NULL)
	{
		fn_007330b0(record);
	}
}

extern char *g_00c7fe68;
extern int g_00c7fe58;
extern int g_00c7fe5c;
extern CRITICAL_SECTION g_00c819e0;
extern HANDLE g_00c7fe64;
extern const char *g_0088e2c0;
int fn_00733340(CRITICAL_SECTION *section, int *initialized);
int __fastcall fn_00733190(HANDLE *mutex, const char *name, int *initialized);

// HYPOTHESIS: the first record initializes the shared mutex. The links
// at +0x10 and +0x14 correspond to those released by 0x007330b0.
// FUNCTION: STARFLEETOP 0x00732fa0
char *__fastcall fn_00732fa0(char *pool, unsigned long value)
{
	char *record = (char *)fn_00732370(0x18);
	if (!record)
	{
		fn_00733b80(pool, 2);
	}
	if (!record)
	{
failed:
		return 0;
	}
	*(char **)record = pool;
	*(unsigned long *)(record + 8) = value;
	*(HANDLE *)(record + 0x0c) = 0;
	*(unsigned long *)(record + 4) = 0;
	if (g_00c7fe68)
	{
		*(char **)(record + 0x14) = g_00c7fe68;
		*(char **)(record + 0x10) = *(char **)(g_00c7fe68 + 0x10);
		*(char **)(*(char **)(g_00c7fe68 + 0x10) + 0x14) = record;
		*(char **)(g_00c7fe68 + 0x10) = record;
	}
	else
	{
		int initialized = 0;
		if (!fn_00733340(&g_00c819e0, &g_00c7fe58) ||
		    (g_00c7fe64 && WaitForSingleObject(g_00c7fe64, INFINITE) != WAIT_OBJECT_0))
			goto failed;
		++g_00c7fe5c;
		fn_00733190(&g_00c7fe64, g_0088e2c0, &initialized);
		--g_00c7fe5c;
		if (g_00c7fe64)
			ReleaseMutex(g_00c7fe64);
		LeaveCriticalSection(&g_00c819e0);
		*(char **)(record + 0x14) = record;
		*(char **)(record + 0x10) = record;
		g_00c7fe68 = record;
	}
	return record;
}
