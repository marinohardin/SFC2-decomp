#include "Source/network/NetMsgClass.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"

extern tEntityMgr g_008e1060;

// The effect is in unsorted/tFx_Corpses.h; empty lines keep the line numbers.
#include "unsorted/tFx_Corpses.h"


















// The class is in unsorted/tEntity_Corpses.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Corpses.h"
















// HYPOTHESIS: returns the effect object the entity keeps; 0x004edc1e takes no argument.
tFx_Corpses *fn_004edc1e();

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
void fn_0040ed22(tSFCStream &s, unsigned char flags);
void fn_0040ecfd(char *text, tSFCStream &s, unsigned char flags);
void fn_0040e689(tSFCStream &s);
void fn_0040e9df(long *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040e691(tSFCStream &s);

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00411f2c
void fn_00411f2c()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4); its name is not known.
// FUNCTION: STARFLEETOP 0x00411f3d
tMatrix g_008e0968;

// FUNCTION: STARFLEETOP 0x00411f4f
tEntity_Corpses::tEntity_Corpses()
	: field_0x1bc(fn_004edc1e())
{
	fProperties |= 3;
	fClassification |= 1;
	strcpy((char *)&field_0x11c, "KDEAD");
	tPoint3 pos(0.0f, 0.0f, 0.0f);
	fn_0041089e(&pos);
}

// FUNCTION: STARFLEETOP 0x00411fc0
void tEntity_Corpses::vfunction67(long aID)
{
	field_0x1c0 = aID;
}

// FUNCTION: STARFLEETOP 0x00411fcd
int tEntity_Corpses::vfunction18()
{
	return 0x15;
}

// FUNCTION: STARFLEETOP 0x00411fd1
// FUNCTION: STARFLEETOP 0x00411fed
tEntity_Corpses::~tEntity_Corpses()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041203a
void tEntity_Corpses::vfunction11(tSFCStream &s, int32u mode)
{
	fn_0040ed22(s, mode);
	fn_0040ecfd("EntityCorpses:", s, mode);
	fn_0040e689(s);
	fn_0040e9df(&field_0x1c0, s, mode, "fParentID");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x00412085
void tEntity_Corpses::vfunction5()
{
	if (!fIsAlive)
	{
		static tObject_0040ce21 marker("Pufft! oh it dead already.");
	}
	else
	{
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fID))
		{
			gNetControl.mQueueMsg(0, tNetMsg::kKillEntity, fID, 0.0);
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004120e9 _$E6

// FUNCTION: STARFLEETOP 0x004120ea
void tEntity_Corpses::vfunction3()
{
	tPhysicalEntity::vfunction3();
	if (field_0x1bc)
	{
		field_0x1bc->vfunction12(fCurrPos, fCurrPos, 1.0f);
	}
}
