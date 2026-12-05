#include "Source/network/NetMsgClass.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: only the slots up to the last one called (offset 0x2c) are declared; the base the
// exe's RTTI gives, tFx_Base, is declared only inside another unit and is left out here.
class tFx_Corpses
{
public:
	virtual ~tFx_Corpses();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	// HYPOTHESIS: two points and a float; 0x004120ea passes the entity's position twice and 1.0.
	virtual void vfunction12(const tPoint3 &aPoint1, const tPoint3 &aPoint2, float aValue);
};

// HYPOTHESIS: only the overrides at slots 2, 4, 10 and 17, the new slot 66 and the members at 0x1bc and 0x1c0 are declared.
class tEntity_Corpses : public tPhysicalEntity
{
public:
	tEntity_Corpses();
	virtual ~tEntity_Corpses();
	virtual void vfunction3();
	virtual void vfunction5();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();
	// HYPOTHESIS: the first slot this class adds; it sets the parent's ID.
	virtual void vfunction67(long aID);

	tFx_Corpses *field_0x1bc;
	// HYPOTHESIS: the parent's ID; 0x0041203a saves it as "fParentID".
	long field_0x1c0;
};

// HYPOTHESIS: returns the effect object the entity keeps; 0x004edc1e takes no argument.
tFx_Corpses *fn_004edc1e();

void __cdecl fn_007364c0(char *aDest, const char *aSource);
void fn_0040ed22(tSFCStream &s, unsigned char flags);
void fn_0040ecfd(char *text, tSFCStream &s, unsigned char flags);
void fn_0040e689(tSFCStream &s);
void fn_0040e9df(long *value, tSFCStream &s, unsigned char flags, char *name);
void fn_0040e691(tSFCStream &s);

// FUNCTION: STARFLEETOP 0x00411f4f
tEntity_Corpses::tEntity_Corpses()
	: field_0x1bc(fn_004edc1e())
{
	fProperties |= 3;
	fClassification |= 1;
	fn_007364c0((char *)&field_0x11c, "KDEAD");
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

// FUNCTION: STARFLEETOP 0x004120ea
void tEntity_Corpses::vfunction3()
{
	tPhysicalEntity::vfunction3();
	if (field_0x1bc)
	{
		field_0x1bc->vfunction12(fCurrPos, fCurrPos, 1.0f);
	}
}
