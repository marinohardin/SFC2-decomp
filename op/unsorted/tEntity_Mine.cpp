#include "Source/entity/entity_physical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"

extern double g_0090bef0;
extern tEntityMgr g_008e1060;
extern float g_008e0abc;
extern float g_0090bee0;
// HYPOTHESIS: returns the object the entity draws, looked up by name; 0x004128e0 passes the
// result to 0x00413a8d.
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

void fn_0040e689(tSFCStream &s);
void fn_0040e691(tSFCStream &s);
void fn_0040e9df(long *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040ea8a(unsigned char *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eafc(unsigned char *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040eb35(float *aValue, tSFCStream &s, unsigned char mode, char *aText);
void fn_0040ecfd(char *aTitle, tSFCStream &s, unsigned char mode);
void fn_0040ed22(tSFCStream &s, unsigned char mode);

// HYPOTHESIS: only the constructor, the destructor, the override at slot 17, the members the exact functions use and
// their accessors are declared; the base the exe's RTTI gives for tEntity_Mine is assumed to be tPhysicalEntity.
class tEntity_Mine : public tPhysicalEntity
{
public:
	tEntity_Mine();
	virtual ~tEntity_Mine();
	virtual void vfunction3();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	// HYPOTHESIS: slot 66, the first after tPhysicalEntity's; 0x00412bf4 passes it 1, and the
	// parameter may be a bool.
	virtual void vfunction67(char aValue);
	virtual void fn_00412981(int aValue);
	virtual int fn_0041298e();
	// HYPOTHESIS: the parameter is a one-byte value; it may be a bool.
	virtual void fn_00412999(char aValue);
	virtual char fn_004129a6();
	virtual char fn_004129ad();
	virtual char fn_004129db();

	// HYPOTHESIS: a non-virtual member of this class; the symbol table gives the address no class, but it
	// lies among this class's functions and tests the flags at 0x1d0.
	void fn_004129e2();

	char field_0x1bc;
	char field_0x1bd[0x3];
	// HYPOTHESIS: an int; 0x004129e2 stores the same value into it as into tPhysicalEntity's 0x1b4 and 0x1b8.
	int field_0x1c0;
	char field_0x1c4;
	char field_0x1c5[0x3];
	int field_0x1c8;
	// HYPOTHESIS: a float; the constructor stores 0.0 into it with fldz and fstp.
	float field_0x1cc;
	char field_0x1d0;
	char field_0x1d1[0x7];
	// HYPOTHESIS: a time; the constructor stores the clock at 0x0090bef0 plus a constant.
	double field_0x1d8;
};

// FUNCTION: STARFLEETOP 0x004128e0
tEntity_Mine::tEntity_Mine()
{
	fClassification |= 0x4000;
	field_0x1bc = 0xa;
	double now = g_0090bef0;
	field_0x1d8 = now + 10.0;
	field_0x1c0 = field_0x1b4 = field_0x1b8 = 0x100;
	fn_00413a8d(fn_0042f39a("assets/models/XMn/XMn.mod"));
	field_0x1c4 = 0;
	field_0x1cc = 0.0f;
	tPoint3 pos(0.0f, 0.0f, 0.0f);
	fn_0041089e(&pos);
}

// FUNCTION: STARFLEETOP 0x00412981
void tEntity_Mine::fn_00412981(int aValue)
{
	field_0x1c8 = aValue;
}

// FUNCTION: STARFLEETOP 0x0041298e
int tEntity_Mine::fn_0041298e()
{
	return field_0x1c8;
}

// FUNCTION: STARFLEETOP 0x00412995
int tEntity_Mine::vfunction18()
{
	return 0x14;
}

// FUNCTION: STARFLEETOP 0x00412999
void tEntity_Mine::fn_00412999(char aValue)
{
	field_0x1d0 = aValue;
}

// FUNCTION: STARFLEETOP 0x004129a6
char tEntity_Mine::fn_004129a6()
{
	return field_0x1d0;
}

// FUNCTION: STARFLEETOP 0x004129ad
char tEntity_Mine::fn_004129ad()
{
	return field_0x1c4;
}

// The original only sets the virtual table (0x00796acc) and jumps to ~tPhysicalEntity (0x00413dd6).
// FUNCTION: STARFLEETOP 0x004129b4
// FUNCTION: STARFLEETOP 0x004129d0
tEntity_Mine::~tEntity_Mine()
{
}

// FUNCTION: STARFLEETOP 0x004129db
char tEntity_Mine::fn_004129db()
{
	return field_0x1bc;
}

// FUNCTION: STARFLEETOP 0x004129e2
void tEntity_Mine::fn_004129e2()
{
	if (field_0x1d0 & 2)
	{
		field_0x1bc = 0x23;
		field_0x1b8 = 0x180;
		field_0x1b4 = 0x180;
		field_0x1c0 = 0x180;
	}
	fProperties &= ~2;
	fProperties |= 1;
}

// HYPOTHESIS: the members cast here may be declared unsigned char and long in the original; the
// casts give the archive helpers' parameter types.
// FUNCTION: STARFLEETOP 0x00412a14
void tEntity_Mine::vfunction11(tSFCStream &s, int32u mode)
{
	fn_0040ed22(s, mode);
	fn_0040ecfd("EntityMine:", s, mode);
	fn_0040e689(s);
	fn_0040ea8a((unsigned char *)&field_0x1bc, s, mode, "fMineDamage");
	fn_0040e9df((long *)&field_0x1c0, s, mode, "fHealth");
	fn_0040eafc((unsigned char *)&field_0x1c4, s, mode, "fActivated");
	fn_0040e9df((long *)&field_0x1c8, s, mode, "fParentID");
	fn_0040eb35(&field_0x1cc, s, mode, "fPercentOfTimeSinceLastCheck");
	fn_0040ea8a((unsigned char *)&field_0x1d0, s, mode, "fType");
	fn_0040e691(s);
}

// FUNCTION: STARFLEETOP 0x00412bf4
void tEntity_Mine::vfunction26(short a1, int a2, int a3, int a4, int a5)
{
	field_0x1c0 -= a2;
	if (field_0x1c0 <= 0)
	{
		if (a4 == 5)
			vfunction5();
		else
			vfunction67(1);
	}
}

// FUNCTION: STARFLEETOP 0x00412c1e
void tEntity_Mine::vfunction3()
{
	tPhysicalEntity::vfunction3();
	if (!g_00967af4->vfunction4())
	{
		if (!field_0x1c4)
		{
			if (field_0x1cc > 0.03f)
			{
				if (fID < 0)
				{
					vfunction51();
					field_0x1c4 = 1;
				}
				else
				{
					float distance = g_008e1060.mGetDistanceFromEntities(field_0x1c8, fID);
					// MATCH-ONLY: the store is written in both arms; a single store after the if
					// gives the last compare's branch the opposite sense.
					if (distance > g_008e0abc || distance == -1.0f)
					{
						vfunction51();
						field_0x1c4 = 1;
						field_0x1cc = 0.0f;
					}
					else
						field_0x1cc = 0.0f;
				}
			}
			else
				field_0x1cc += g_0090bee0;
		}
		else if (g_008e1060.fn_004235fa(fID))
		{
			if (field_0x1cc > 0.03f)
				vfunction67(1);
			else
				field_0x1cc += g_0090bee0;
		}
	}
	if (g_0090bef0 > field_0x1d8)
		vfunction5();
}
