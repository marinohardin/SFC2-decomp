// Unit:      unsorted/fn_00730000.cpp
// Functions: 0x007301b0 to 0x00730f10, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: each 64K page has a descriptor at +0x10, and the
// byte immediately preceding a block indexes a table of free lists.
// FUNCTION: STARFLEETOP 0x00730340
void __fastcall fn_00730340(char *block)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	char **head = (char **)(*(char **)page + 0x1fc) + (unsigned char)block[-1];
	*(char **)block = *head;
	*head = block;
	--*(unsigned short *)(page + 8);
}

#include <string.h>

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
		char **link = (char **)(block + 2);
		entry = *link;
		*(char **)(*(char **)(block + 6) + 2) = *link;
		*(char **)(*(char **)(block + 2) + 6) = *(char **)(block + 6);
		*block |= 1;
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
