// Unit:      unsorted/fn_00408000.cpp
// Functions: 0x004082c3 to 0x00408867, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <string.h>

#include "unsorted/fn_00406c05_Source.h"
#include "unsorted/tShipSpecs.h"

int fn_0040f9ea(char *a, char *b);

// HYPOTHESIS: the class of 0x004082c3 is unknown; it hands itself to the ship specs it creates.
class fn_004082c3_Source
{
public:
	tShipSpecs *fn_004082c3();
};

// FUNCTION: STARFLEETOP 0x004082c3
tShipSpecs *fn_004082c3_Source::fn_004082c3()
{
	tShipSpecs *specs = new tShipSpecs;
	if (!specs)
		return 0;
	specs->fn_00408bc8(this);
	specs->vfunction2();
	return specs;
}

// The index of name in names, or defaultIndex when it is not there.
// FUNCTION: STARFLEETOP 0x00408320
int __stdcall fn_00408320(char *name, char **names, int count, int defaultIndex)
{
	if (name && names && *name)
	{
		for (int i = 0; i < count; i++)
		{
			if (fn_0040f9ea(name, names[i]) == 0)
				return i;
		}
	}
	return defaultIndex;
}

// FUNCTION: STARFLEETOP 0x00408365
int fn_00406c05_Source::fn_00408365(const char* s, int def)
{
	long value = def;
	if (s && *s)
	{
		sscanf(s, "%ld", &value);
		return value;
	}
	return def;
}

// FUNCTION: STARFLEETOP 0x00408393
float fn_00406c05_Source::fn_00408393(const char* s, float def)
{
	float value = def;
	if (s && *s)
	{
		sscanf(s, "%e", &value);
		return value;
	}
	return def;
}

// Copies the field of src that ends at separator or at the end of the line into dst, without
// the blanks and commas around it. remaining is the length of src and loses what was read;
// the result is the text after the field, or 0 when none is left.
// FUNCTION: STARFLEETOP 0x004083c7
char *__stdcall fn_004083c7(char *dst, char *src, int size, int *remaining, char separator)
{
	if (*remaining && src)
	{
		char *end = strchr(src, separator);
		char *eol = strchr(src, '\n');
		if (!end || end > eol)
			end = eol;

		int length;
		if (!end)
		{
			length = *remaining;
			*remaining = 0;
		}
		else
		{
			length = end - src;
			*remaining -= length + 1;
		}
		if (length > size - 1)
			length = size - 1;

		int i = 0;
		while ((src[i] == ' ' || src[i] == ',' || src[i] == '\t') && length > 0)
		{
			i++;
			length--;
		}
		if (length > 0)
			memcpy(dst, src + i, length);
		dst[length] = 0;

		for (i = length - 1; (src[i] == ' ' || src[i] == ',' || src[i] == '\t') && i >= 0; i--)
			dst[i] = 0;

		if (*remaining)
			return end + 1;
	}
	return 0;
}
