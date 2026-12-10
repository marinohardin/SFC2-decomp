//	tCommandHelmDefendEntity.cpp: tCommandHelmDefendEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

class tCommandHelmDefendEntity : public tShipCommand
{
public:
	tCommandHelmDefendEntity(int param_1, int param_2, float param_3, int param_4);
	// The copy constructor (0x005246f8, called out of line by the clone) is the compiler's own:
	// the original sets this class's vtable after the members are copied.
	virtual int vfunction1();               // 0x005246c1, clones the command

	int field_10;                           // +0x10, the second constructor argument
	float field_14;                         // +0x14, the third constructor argument
	int field_18;                           // +0x18, the fourth constructor argument
	char field_1c;                          // +0x1c, set when field_14 is -1; the clone allocates 0x20 bytes
};

// FUNCTION: STARFLEETOP 0x0052467d
tCommandHelmDefendEntity::tCommandHelmDefendEntity(int param_1, int param_2, float param_3, int param_4)
	: tShipCommand(0xe, param_1)
{
	field_10 = param_2;
	field_14 = param_3;
	field_18 = param_4;
	if (field_14 == -1.0f)
		field_1c = 1;
	else
		field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x005246c1
int tCommandHelmDefendEntity::vfunction1()
{
	return (int)new tCommandHelmDefendEntity(*this);
}

// FUNCTION: STARFLEETOP 0x005246f8 ??0tCommandHelmDefendEntity@@QAE@ABV0@@Z
