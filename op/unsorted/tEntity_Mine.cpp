#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the destructor, the override at slot 17, the members at 0x1bc, 0x1c4, 0x1c8 and 0x1d0 and their
// accessors are declared; the base the exe's RTTI gives for tEntity_Mine is assumed to be tPhysicalEntity.
class tEntity_Mine : public tPhysicalEntity
{
public:
	virtual ~tEntity_Mine();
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
	char field_0x1cc[0x4];
	char field_0x1d0;
};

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
