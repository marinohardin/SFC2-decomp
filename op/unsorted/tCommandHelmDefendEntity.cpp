//	tCommandHelmDefendEntity.cpp: tCommandHelmDefendEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tCommandHelmDefendEntity.h"

// FUNCTION: STARFLEETOP 0x0052467d
tCommandHelmDefendEntity::tCommandHelmDefendEntity(int param_1, int param_2, float param_3, float param_4)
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
