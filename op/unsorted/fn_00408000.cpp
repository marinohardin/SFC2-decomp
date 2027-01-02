// Unit:      unsorted/fn_00408000.cpp
// Functions: 0x004082c3 to 0x00408867, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <string.h>

#include "Tiger/tbasicfile.h"
#include "unsorted/fn_004021d1_Holder.h"
#include "unsorted/fn_004067db_String.h"
#include "unsorted/fn_00406bdd_Obj.h"
#include "unsorted/fn_00406c05_Obj.h"
#include "unsorted/fn_00406c05_Source.h"
#include "unsorted/fn_00407d98_Object.h"
#include "unsorted/fn_0040a6c3_owner.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tShipSpecManager.h"
#include "unsorted/tShipSpecs.h"

#include "unsorted/fn_0040f9ea.h"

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
char *tShipSpecManager::fn_004083c7(char *dst, char *src, int size, int *remaining, char separator)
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

// Reads the whole of a file into a new buffer and ends it with a zero. size gets the length of
// the buffer, the zero included; the result is 0 when the file cannot be read.
// FUNCTION: STARFLEETOP 0x0040849b
char *tShipSpecManager::fn_0040849b(char *path, int *size)
{
	*size = 0;
	if (path)
	{
		char *buffer = 0;
		tBasicFile *file = tBasicFile::mNewBasicFile();
		try
		{
			if (file == 0)
				throw (unsigned char)0;
			if (!file->mOpenForRead(path))
				throw (unsigned char)0;
			unsigned long length = file->mFileSize();
			if (length == 0)
				throw (unsigned char)0;
			buffer = new char[length + 1];
			if (buffer == 0)
				throw (unsigned char)0;
			if (file->mRead(buffer, length) != length)
				throw (unsigned char)0;
			buffer[length] = 0;
			*size = length + 1;
			file->mClose();
			file->mDispose();
			return buffer;
		}
		catch (unsigned char)
		{
			if (file)
			{
				file->mClose();
				file->mDispose();
			}
			if (buffer)
				delete buffer;
		}
	}
	return 0;
}

// The names of the first and of the last column (unsorted/fn_00407000.cpp).
#include "unsorted/g_008931b0_Owner.h"
#include "unsorted/g_00893198_Owner.h"

// HYPOTHESIS: the ship list columns, 0x38 bytes each, and their number.
extern fn_00406c05_Obj g_008931c8[];
extern int g_0083a7f4;

// HYPOTHESIS: the class is unknown; its getter 0x005e8efe is shared with other classes.
extern tMetaClientMapQueue g_008930f8;

// Loads the ship list: a line of column names, then one line per ship, the fields separated by
// tabs. The result is the complement of the checksum's running value.
// HYPOTHESIS: partial. The instructions agree; only two registers are exchanged: the original
// keeps this in edi and the field size 0x400 in ebx, this build the other way round. The harness
// also knows the two calls of 0x004067db as std::string::compare, not by the name of its claim.
// Tried, same score: one condition for the two continues, the inline step described below, one more
// library header, an inline step around 0x004083c7, one counter for both loops, a local for
// columns[i], 0x400 as a literal or in a local, a local for 0x00406c05's result. Lower: 0x00407d98
// inside that inline step, an inline step for the checksum, the copy's count as a conditional
// expression, and buffer set before text.
// FUNCTION: STARFLEETOP 0x004085c2
long tShipSpecManager::fn_004085c2(char *path)
{
	int remaining = 0;
	char *text = fn_0040849b(path, &remaining);
	if (!text)
		return 0;

	bool started = false;
	bool ended = false;
	char *buffer = text;
	int columnCount = 0;
	int added = 0;
	fn_00406c05_Obj *columns[256];
	char field[0x400];

	while (remaining > 0 && !ended)
	{
		text = fn_004083c7(field, text, sizeof(field), &remaining, '\t');
		if (strlen(field) == 0)
			continue;
		// The casts make the string's inline compare name 0x004067db as its claim does.
		if (!started && ((fn_004067db_String *)&g_008931b0_Owner::g_008931b0)->compare(field) != 0)
			continue;
		started = true;
		if (((fn_004067db_String *)&g_00893198_Owner::g_00893198)->compare(field) == 0)
		{
			ended = true;
			text = fn_004083c7(field, text, sizeof(field), &remaining, '\n');
		}
		else
		{
			columns[columnCount] = 0;
			for (int i = 0; i < g_0083a7f4; i++)
			{
				if (((fn_00406bdd_Obj *)&g_008931c8[i])->fn_00406bdd(field))
				{
					columns[columnCount] = &g_008931c8[i];
					break;
				}
			}
			columnCount++;
		}
	}

	int rows = 0;
	do
	{
		tShipSpecs specs;
		int valid = 0;
		for (int i = 0; i < columnCount; i++)
		{
			text = fn_004083c7(field, text, sizeof(field), &remaining, '\t');
			if (remaining <= 0)
				break;
			if (columns[i])
			{
				if (!columns[i]->fn_00406c05((fn_00406c05_Source *)this, (fn_00406c05_Target *)&specs, field))
				{
					valid = 0;
					break;
				}
				valid = 1;
			}
		}
		if (valid)
		{
			((fn_00407d98_Object *)this)->fn_00407d98(&specs);
			// MATCH-ONLY: one variable holds the copy and then the count, as eax does in the exe.
			// HYPOTHESIS: the original had an inline member here that returned 0 for no copy and 1
			// after adding it; written so, it compiles to the same instructions.
			int copy = (int)((fn_004082c3_Source *)&specs)->fn_004082c3();
			if (copy)
			{
				mAddToBackOfList((tShipSpecs *)copy);
				copy = 1;
			}
			added += copy;
			rows++;
		}
		if (remaining > 0)
			text = fn_004083c7(field, text, sizeof(field), &remaining, '\n');
	} while (remaining > 0);

	((fn_0040a6c3_owner *)this)->fn_0040a6c3(rows);
	delete buffer;

	// HYPOTHESIS: the object at +0x18 is the running checksum that 0x004021d1 also keeps.
	int value = g_008930f8.fn_005e8efe();
	((fn_004021d1_Checksum *)field_0x18)->Update(&value, sizeof(value));
	return ~((fn_004021d1_Checksum *)field_0x18)->m04;
}
