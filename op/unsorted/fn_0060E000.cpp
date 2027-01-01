// Unit:      unsorted/fn_0060E000.cpp
// Functions: 0x0060e006 to 0x0060e30e, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>
#include <vector>
#include "unsorted/C_0060e11e.h"

#include "Tiger/tstring.h"
#include "unsorted/fn_0060d7c1_Object.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tObject_0096ed60.h"

class tObject;
class tSFCStream;

#include "unsorted/g_00c3abe8_Owner.h"
#include "unsorted/g_00c3abd0_Owner.h"
// MATCH-ONLY: the members seen as the library vectors their users call.
#define g_00c3abe8 (*(std::vector<tObject*>*)&g_00c3abe8_Owner::g_00c3abe8)
#define g_00c3abd0 (*(std::vector<tObject*>*)&g_00c3abd0_Owner::g_00c3abd0)
extern int g_00c3ac3c;
extern void* g_00c3ac40;

void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eba7(tString* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0060de93(char* record);
void fn_0060df57();
bool fn_0060e2a9(const char* a, const char* b);
void fn_0060e2bf(void* p);

// HYPOTHESIS: the next entry of this number after the given one (the first when there is none).
// FUNCTION: STARFLEETOP 0x0060e006
void* fn_0060e006(int number, void* after)
{
	fn_0060d7c1_Object* found = 0;
	int start = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		if (after == 0)
			break;
		start++;
		if (g_00c3abe8[i] == after)
			break;
	}
	for (int j = start; j < g_00c3ac3c; j++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[j];
		if (entry->m_44 == number)
		{
			found = entry;
			break;
		}
	}
	fn_0060e2bf(found);
	return g_00c3ac40;
}

// HYPOTHESIS: as 0x0060e006, for the entries of this kind that have the race's bit.
// FUNCTION: STARFLEETOP 0x0060e061
void* fn_0060e061(int race, int kind, void* after)
{
	fn_0060d7c1_Object* found = 0;
	int start = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		if (after == 0)
			break;
		start++;
		if (g_00c3abe8[i] == after)
			break;
	}
	for (int j = start; j < g_00c3ac3c; j++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[j];
		if ((entry->m_48 & (1 << race)) && entry->m_44 == kind)
		{
			found = entry;
			break;
		}
	}
	fn_0060e2bf(found);
	return g_00c3ac40;
}

// FUNCTION: STARFLEETOP 0x0060e0cf
const char* fn_0060e0cf(short aIndex)
{
	g_00c3ac40 = 0;
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
		if (entry->m_138 == aIndex)
		{
			g_00c3ac40 = entry;
			if (entry)
				return entry->m_04.c_str();
			break;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0060e11e
C_0060e11e* fn_0060e11e()
{
	return (C_0060e11e*)g_00c3ac40;
}

// HYPOTHESIS: 8 is the answer when there is no current entry.
// FUNCTION: STARFLEETOP 0x0060e124
int fn_0060e124()
{
	if (g_00c3ac40)
		return ((fn_0060d7c1_Object*)g_00c3ac40)->m_44;
	return 8;
}

// FUNCTION: STARFLEETOP 0x0060e135
void fn_0060e135()
{
	for (int i = 0; i < g_00c3ac3c; i++)
		((fn_0060d7c1_Object*)g_00c3abe8[i])->m_13c = 0;
	g_00c3abd0.clear();
	fn_0060df57();
}

// HYPOTHESIS: the script name of the entry with this title and kind; an entry of kind 1 also
// serves for kind 0.
// FUNCTION: STARFLEETOP 0x0060e173
const char* fn_0060e173(const tString& aName, int aKind)
{
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		if (((fn_0060d7c1_Object*)g_00c3abe8[i])->m_14.c_str() == aName)
		{
			fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
			if (entry->m_44 == aKind || (entry->m_44 == 1 && aKind == 0))
				return ((fn_0060d7c1_Object*)g_00c3abe8[i])->m_04.c_str();
		}
	}
	return 0;
}

// HYPOTHESIS: as 0x0060e173, for any kind.
// FUNCTION: STARFLEETOP 0x0060e219
const char* fn_0060e219(const tString& name)
{
	for (int i = 0; i < g_00c3ac3c; i++)
	{
		if (((fn_0060d7c1_Object*)g_00c3abe8[i])->m_14.c_str() == name)
			return ((fn_0060d7c1_Object*)g_00c3abe8[i])->m_04.c_str();
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0060e2a9
bool fn_0060e2a9(const char* a, const char* b)
{
	return stricmp(a, b) == 0 ? true : false;
}

// HYPOTHESIS: makes the entry the current one and loads the script library of its name.
// FUNCTION: STARFLEETOP 0x0060e2bf
void fn_0060e2bf(void* p)
{
	g_00c3ac40 = p;
	if (p)
	{
		gObject_0096ed60.fn_0052bf92(((fn_0060d7c1_Object*)p)->m_04.c_str());
		((fn_0052cd0f_owner*)&gObject_0096ed60)->fn_0052ce47((int)g_00c3ac40);
		if (((fn_0060d7c1_Object*)g_00c3ac40)->m_44 == 2)
			g_p0096d5d8->m24 = 1;
		else
			g_p0096d5d8->m24 = 0;
	}
}

// HYPOTHESIS: streams when each entry was last used and the names of the scheduled entries.
// FUNCTION: STARFLEETOP 0x0060e30e
void fn_0060e30e(tSFCStream& s, unsigned mode)
{
	tString name;
	long count;
	if (mode & 1)
	{
		long lastUsed;
		fn_0060e135();
		fn_0040e9df(&count, s, mode, "fNumMissions");
		while (count--)
		{
			fn_0040eba7(&name, s, mode, "FileName");
			fn_0040e9df(&lastUsed, s, mode, "fLastUsed");
			for (int i = 0; i < g_00c3ac3c; i++)
			{
				fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
				if (entry && fn_0060e2a9(entry->m_04.c_str(), name.mCharStr(0)))
				{
					entry->m_13c = lastUsed;
					break;
				}
			}
		}
		fn_0040e9df(&count, s, mode, "schedule_count");
		while (count--)
		{
			fn_0040eba7(&name, s, mode, "MissionName");
			fn_0060de93((char*)&name);
		}
	}
	else
	{
		fn_0040e9df((long*)&g_00c3ac3c, s, mode, "fNumMissions");
		for (int i = 0; i < g_00c3ac3c; i++)
		{
			fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)g_00c3abe8[i];
			if (entry)
			{
				name = entry->m_04.c_str();
				fn_0040eba7(&name, s, mode, "FileName");
				fn_0040e9df((long*)&entry->m_13c, s, mode, "fLastUsed");
			}
		}
		count = g_00c3abd0.size();
		fn_0040e9df(&count, s, mode, "schedule_count");
		for (std::vector<tObject*>::iterator it = g_00c3abd0.begin(); it != g_00c3abd0.end(); ++it)
		{
			fn_0060d7c1_Object* entry = (fn_0060d7c1_Object*)*it;
			if (entry)
				name = entry->m_04.c_str();
			else
				name = "";
			fn_0040eba7(&name, s, mode, "MissionName");
		}
	}
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060e540
void fn_0060e540()
{
	atexit( fn_004bd431 );
}
