//	tEntity_Mine.h: tEntity_Mine, a space mine.
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntity_Mine_h
#define tEntity_Mine_h 1

#include "Source/entity/entity_physical.h"

// HYPOTHESIS: only the constructor, the destructor, the override at slot 17, the members the exact functions use and
// their accessors are declared; the base the exe's RTTI gives for tEntity_Mine is assumed to be tPhysicalEntity.
class tEntity_Mine : public tPhysicalEntity
{
public:
	tEntity_Mine();
	virtual ~tEntity_Mine();
	virtual void vfunction3();
	virtual void vfunction5();
	virtual void vfunction11(tSFCStream &s, int32u mode);
	virtual int vfunction18();
	virtual void vfunction26(short a1, int a2, int a3, int a4, int a5);
	// The slots tPhysicalEntity leaves pure (62, 64 and 65); the vftable holds bodies the linker
	// folded with other classes' (0x00504078 twice, 0x0041c23c).
	virtual float vfunction63();
	virtual float vfunction65();
	virtual short vfunction66(char aValue);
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

#endif	// tEntity_Mine_h
