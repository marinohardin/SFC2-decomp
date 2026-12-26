// Unit:      unsorted/fn_00732000.cpp
// Functions: 0x00732060 to 0x00732fa0, 29 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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
			unsigned long available = info.RegionSize + ((char *)info.BaseAddress - current);
			unsigned long bytes = size < available ? size : available;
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
	if (VirtualFree(start, size, MEM_DECOMMIT))
		return 1;
	do
	{
		MEMORY_BASIC_INFORMATION info;
		VirtualQuery(start, &info, sizeof(info));
		unsigned long available = (char *)info.BaseAddress + info.RegionSize - start;
		unsigned long bytes = size < available ? size : available;
		if (info.State != MEM_RESERVE)
		{
			if (info.State == MEM_FREE || !VirtualFree(start, bytes, MEM_DECOMMIT))
				return 0;
		}
		start += bytes;
		size -= bytes;
	} while (size);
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

char *__fastcall fn_00732fa0(char *pool, unsigned long value);
int __fastcall fn_007331d0(char *pool, LPSECURITY_ATTRIBUTES security);

// HYPOTHESIS: a __fastcall free function on the record; only ecx is evident at the call.
void __fastcall fn_007330b0(char* record);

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

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00732f60_owner
{
public:
	int fn_00732f60(int a1, int a2);
};

// FUNCTION: STARFLEETOP 0x00732f60
int fn_00732f60_owner::fn_00732f60(int a1, int a2)
{
	return 1;
}

// HYPOTHESIS: the callee returns a pointer to a record; its type is unknown.
char* fn_00733170();

// FUNCTION: STARFLEETOP 0x00732f70
char* fn_00732f70()
{
	return fn_00733170() + 4;
}

// FUNCTION: STARFLEETOP 0x00732f80
void fn_00732f80()
{
	char* record = fn_00733170();
	if (record != NULL)
	{
		fn_007330b0(record);
	}
}
