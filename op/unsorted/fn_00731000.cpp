// Unit:      unsorted/fn_00731000.cpp
// Functions: 0x007310b0 to 0x00731fe0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

int __fastcall fn_00732060(char *region);
int __fastcall fn_00732110(char *region);

unsigned long fn_00731270(void *memory);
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

char *fn_00731380();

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

int __fastcall fn_007315d0(char *pool, char **state, int mode, unsigned short kind);
int __fastcall fn_00731ee0(char *pool);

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

int __fastcall fn_00731a00(char *pool, char *block);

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
