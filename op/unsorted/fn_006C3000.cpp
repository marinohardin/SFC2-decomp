// Unit:      unsorted/fn_006C3000.cpp
// Functions: 0x006c3040 to 0x006c3f80, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

int fn_006c2fe0(int *buffer, int length);

// FUNCTION: STARFLEETOP 0x006c3040
int fn_006c3040(int *object, const char *text)
{
	if (object[1] == 2)
		return 1;
	int length = strlen(text);
	if (!fn_006c2fe0(object + 0x114 / 4, length + 2))
		return 0;
	memcpy((char *)object[0x114 / 4] + object[0x118 / 4], text, length);
	object[0x118 / 4] += length;
	((char *)object[0x114 / 4])[object[0x118 / 4]] = '\r';
	object[0x118 / 4]++;
	((char *)object[0x114 / 4])[object[0x118 / 4]] = '\n';
	object[0x118 / 4]++;
	return 1;
}
