//	tCommandHelmFollowEntity.cpp: tCommandHelmFollowEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

class tCommandHelmFollowEntity : public tShipCommand
{
public:
	tCommandHelmFollowEntity(int param_1, int param_2);

	int field_10;                           // +0x10, the first constructor argument
};

// FUNCTION: STARFLEETOP 0x0052441f
tCommandHelmFollowEntity::tCommandHelmFollowEntity(int param_1, int param_2)
	: tShipCommand(0xd, param_2)
{
	field_10 = param_1;
}
