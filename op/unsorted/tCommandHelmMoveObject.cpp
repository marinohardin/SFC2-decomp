//	tCommandHelmMoveObject.cpp: tCommandHelmMoveObject, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "Tiger/tvectormath.h"
#include "unsorted/tShipCommand.h"

class tCommandHelmMoveObject : public tShipCommand
{
public:
	tCommandHelmMoveObject(int param_1, float param_2, float param_3, float param_4, int param_5);
	virtual int vfunction1();               // 0x00524772, clones the command

	// HYPOTHESIS: the three arguments after the first are a point's coordinates. A member with an
	// inline constructor puts the vtable store after all four stores, as in the original.
	tPoint3 field_10;                       // +0x10, the second to fourth constructor arguments
	int field_1c;                           // +0x1c, the fifth constructor argument
};

// FUNCTION: STARFLEETOP 0x0052473d
tCommandHelmMoveObject::tCommandHelmMoveObject(int param_1, float param_2, float param_3, float param_4, int param_5)
	: tShipCommand(0xf, param_1), field_10(param_2, param_3, param_4), field_1c(param_5)
{
}

// FUNCTION: STARFLEETOP 0x00524772
int tCommandHelmMoveObject::vfunction1()
{
	return (int)new tCommandHelmMoveObject(*this);
}

// The compiler's own copy constructor, emitted for the clone above.
// FUNCTION: STARFLEETOP 0x005247a9 ??0tCommandHelmMoveObject@@QAE@ABV0@@Z
