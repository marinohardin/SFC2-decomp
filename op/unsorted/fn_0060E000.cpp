// Unit:      unsorted/fn_0060E000.cpp
// Functions: 0x0060e006 to 0x0060e30e, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/fn_0060d7c1_Object.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/tObject_0096ed60.h"

class tObject;

extern std::vector<tObject*> g_00c3abe8;
extern std::vector<tObject*> g_00c3abd0;
extern int g_00c3ac3c;
extern void* g_00c3ac40;

void fn_0060df57();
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

// FUNCTION: STARFLEETOP 0x0060e135
void fn_0060e135()
{
	for (int i = 0; i < g_00c3ac3c; i++)
		((fn_0060d7c1_Object*)g_00c3abe8[i])->m_13c = 0;
	g_00c3abd0.clear();
	fn_0060df57();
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
