//	tCommandHelmMoveObject.cpp: tCommandHelmMoveObject, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "Tiger/tvectormath.h"
#include "unsorted/tShipCommand.h"

class tCommandHelmMoveObject : public tShipCommand
{
public:
	tCommandHelmMoveObject(int param_1, int param_2, tPoint3 param_3);
	virtual int vfunction1();               // 0x00524772, clones the command

	int field_10;                           // +0x10, the second constructor argument
	tPoint3 field_14;                       // +0x14, the point, which 0x0052ecf4 passes by value
};

// FUNCTION: STARFLEETOP 0x0052473d
tCommandHelmMoveObject::tCommandHelmMoveObject(int param_1, int param_2, tPoint3 param_3)
	: tShipCommand(0xf, param_1), field_10(param_2), field_14(param_3)
{
}

// FUNCTION: STARFLEETOP 0x00524772
int tCommandHelmMoveObject::vfunction1()
{
	return (int)new tCommandHelmMoveObject(*this);
}

// The compiler's own copy constructor, emitted for the clone above.
// FUNCTION: STARFLEETOP 0x005247a9 ??0tCommandHelmMoveObject@@QAE@ABV0@@Z
