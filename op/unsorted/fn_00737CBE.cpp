// Unit:      unsorted/fn_00737CBE.cpp
// Functions: 0x00737cbe to 0x00737fad, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the vftable prefix points to the complete object locator.
// Its displacement fields are read at +4 and +8 by the dynamic cast path.
// FUNCTION: STARFLEETOP 0x00737cbe
char* fn_00737cbe(char* object)
{
	const int* locator = (*(const int***)object)[-1];
	char* base = object - locator[1];
	if (locator[2])
		base += *(int*)(object - locator[2]);
	return base;
}

#include <string.h>

// HYPOTHESIS: the locator's +0x10 field addresses the hierarchy. Its +8 and
// +12 fields give the base count and the array of descriptor pointers.
// A type descriptor's name starts eight bytes into the descriptor.
// FUNCTION: STARFLEETOP 0x00737cd8
const int* fn_00737cd8(char*, const int* locator, const char*, int, const char* target)
{
	unsigned int index;
	const int** bases;
	index = 0;
	bases = (const int**)((const int*)locator[4])[3];
	for (; index < (unsigned int)((const int*)locator[4])[2]; ++index, ++bases)
	{
		const int* base = *bases;
		const char* type = (const char*)base[0];
		if ((type == target || !strcmp(type + 8, target + 8)) && !(base[5] & 1))
			return base;
	}
	return 0;
}

// HYPOTHESIS: the locator's +0x10 field addresses the hierarchy. Its +8 and
// +12 fields give the base count and the array of descriptor pointers.
// A type descriptor's name starts eight bytes into the descriptor.
int fn_00737f63(char* object, const int* offsets);

// FUNCTION: STARFLEETOP 0x00737d32
const int* fn_00737d32(char* object, const int* locator, const char* source, int offset, const char* target)
{
	const int* hierarchy = (const int*)locator[4];
	const int** bases = (const int**)hierarchy[3];
	const int* base;
	unsigned int i;
	for (i = 0; i < (unsigned int)((const int*)locator[4])[2]; ++i, ++bases)
	{
		base = *bases;
		const char* type = (const char*)base[0];
		if (type == target || !strcmp(type + 8, target + 8))
		{
			const int** children = bases + 1;
			for (unsigned int n = 0; n < (unsigned int)base[1]; ++n, ++children)
			{
				const int* child = *children;
				const char* name = (const char*)child[0];
				if ((name == source || !strcmp(name + 8, source + 8)) &&
					fn_00737f63(object, child + 2) == offset)
					goto done;
			}
		}
	}
	bases = (const int**)((const int*)locator[4])[3];
	for (i = 0; i < (unsigned int)((const int*)locator[4])[2]; ++i, ++bases)
	{
		base = *bases;
		const char* type = (const char*)base[0];
		if ((type == target || !strcmp(type + 8, target + 8)) && !(base[5] & 3))
			goto done;
	}
	return 0;
done:
	return base;
}
