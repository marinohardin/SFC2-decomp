#include "unsorted/tNode_0042f467.h"
#include "unsorted/t3DVisual_Model.h"
#include "unsorted/fn_0042d5ff_owner.h"
#include "unsorted/fn_008cc620_object.h"

#include <stdio.h>
#include <string.h>

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
void fn_0073a510(char *aString);
extern char g_008f5910[];
extern t3DVisual_Model *g_008f5974;
extern fn_0042d5ff_owner g_008f5340;
bool fn_0042f806(const char *name);
long fn_0042f756(const char *name, const char *format);

// Unit:      unsorted/fn_0042F421.cpp
// Functions: 0x0042f421 to 0x0042f806, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: tMatrix declares no destructor here.
// FUNCTION: STARFLEETOP 0x0042f3fe
void fn_0042f3fe()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x008f5978; its name is not known.
// FUNCTION: STARFLEETOP 0x0042f40f
tMatrix g_008f5978;

// FUNCTION: STARFLEETOP 0x0042f421
tNode_0042f467::tNode_0042f467(const char *name, int length)
{
	mNext = 0;
	mName = 0;
	mPoints = 0;
	mCount = 0;
	m10 = 0;
	mName = new char[length + 1];
	if (mName != 0)
	{
		strncpy(mName, name, length);
		mName[length] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0042f467
tNode_0042f467::~tNode_0042f467()
{
	if (mPoints != 0)
		delete[] mPoints;
	if (mName != 0)
		delete mName;
}

// The original increments the count before it stores, so element 0 is never written; kept.
// FUNCTION: STARFLEETOP 0x0042f488
void tNode_0042f467::fn_0042f488(tEntry_0042fa82 *entry)
{
	if (mCount + 1 >= m10)
	{
		unsigned int size = m10 + 4;
		tPoint3 *old = mPoints;
		tPoint3 *points = new tPoint3[size];
		if (points == 0)
			return;
		if (old != 0)
		{
			memcpy(points, old, mCount * sizeof(tPoint3));
			delete[] old;
		}
		m10 = size;
		mPoints = points;
	}
	mCount++;
	mPoints[mCount] = entry->mPoint;
}

// HYPOTHESIS: 0x004304e4 passes the model's file name on as an int, so the parameter is typed so
// here; the value returned is the model, loaded once and shared through its reference count.
// FUNCTION: STARFLEETOP 0x0042f51a
t3DVisual_Model *fn_0042f51a(int param_1)
{
	// MATCH-ONLY: cast at each use; a local copy of the name turns round an addition in the loop.
	if (param_1 == 0 || *(const char *)param_1 == 0)
		return 0;

	t3DVisual_Model *model;
	for (model = g_008f5974; model != 0; model = model->mNext)
	{
		if (stricmp(model->vfunction5(), (const char *)param_1) == 0)
		{
			model->vfunction3();
			return model;
		}
	}

	char format[260];
	strcpy(format, (const char *)param_1);
	char *slash = strrchr(format, '/');
	if (slash != 0)
		strcpy(slash, "/%s.%s");
	else
		strcpy(format, "%s.%s");

	model = new t3DVisual_Model;
	if (model == 0)
		return 0;
	if (!model->fn_0042fef9((const char *)param_1))
	{
		delete model;
		return 0;
	}

	if (model->m154 != 0)
	{
		for (int i = 0; i < model->m15c; i++)
		{
			tEntry_0042f918 *entry = &model->m158[i];
			char *texture = model->m154 + entry->m18;
			if (*texture != 0 && !fn_0042f806(texture))
			{
				entry->m14 = fn_0042f756(texture, format);
				if (entry->m14 != 0)
				{
					entry->m06 = 0xff;
					entry->m05 = 0xff;
					entry->m04 = 0xff;
					entry->m07 = 0xff;
				}
			}
			if (entry->mFlags & 0x20)
			{
				char *second = model->m154 + entry->m20;
				if (*second != 0 && !fn_0042f806(second))
				{
					entry->m1c = fn_0042f756(second, format);
					if (entry->m1c != 0)
					{
						entry->m06 = 0xff;
						entry->m05 = 0xff;
						entry->m04 = 0xff;
						entry->m07 = 0xff;
					}
				}
			}
		}
	}

	float size = g_008f5340.fn_0042d6ec(model->m14);
	if (size != 0.0f)
	{
		char loaded[16];
		char wanted[16];
		sprintf(loaded, "%2.2f", model->m118);
		sprintf(wanted, "%2.2f", size);
		if (strcmp(loaded, wanted) != 0)
			model->vfunction15(size / model->m118);
	}
	return model;
}

// HYPOTHESIS: loads the texture with the name through the format, trying two extensions; the
// result is the handle, or zero.
// FUNCTION: STARFLEETOP 0x0042f756
long fn_0042f756(const char *name, const char *format)
{
	const char *extensions[2] = { "bmp", "pcx" };
	long handle;
	for (int i = 0; i < 2; i++)
	{
		char path[260];
		sprintf(path, format, name, extensions[i]);
		char flag = 0;
		char *slash = strrchr(path, '/');
		if (slash == 0)
			slash = strrchr(path, '\\');
		char *file;
		if (slash == 0 || (file = slash + 1) == 0)
			file = path;
		if (strncmp(file, "xxx_", 4) == 0)
			flag = 1;
		handle = g_008cc620->vfunction2(path, 1, flag, 0);
		if (handle != 0)
			break;
	}
	return handle;
}

// HYPOTHESIS: a free function; the name is copied into g_008f5910 first.
// FUNCTION: STARFLEETOP 0x0042f806
bool fn_0042f806(const char *name)
{
	strcpy(g_008f5910, name);
	fn_0073a510(g_008f5910);
	if (strstr(g_008f5910, "hardpoint") || strstr(g_008f5910, "pivot") || strstr(g_008f5910, "sfclod"))
		return true;
	return false;
}
