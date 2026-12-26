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

extern char *g_0088e7d0;

// FUNCTION: STARFLEETOP 0x00734c50
char *__fastcall fn_00734c50(char *pool, char *start, unsigned long size)
{
	if (pool)
		return fn_00734860(pool, start, size, (char **)(pool + 0x8c), (char **)(pool + 0x74));
	return fn_00734860(0, start, size, &g_0088e7d0, &g_00c7fe88);
}

char *fn_00732530(char *start, unsigned long size);
extern unsigned long g_00c7fe8c;
extern unsigned long g_00c7fe90;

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
