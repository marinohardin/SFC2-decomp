//	tCommandHelmFollowEntity.cpp: tCommandHelmFollowEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

#include "unsorted/tCommandHelmFollowEntity.h"
// The class that stood here is in that header; the blank lines keep the line numbers.







// FUNCTION: STARFLEETOP 0x0052441f
tCommandHelmFollowEntity::tCommandHelmFollowEntity(int param_1, int param_2)
	: tShipCommand(0xd, param_2)
{
	field_10 = param_1;
}

// FUNCTION: STARFLEETOP 0x00524440
int tCommandHelmFollowEntity::vfunction1()
{
	return (int)new tCommandHelmFollowEntity(*this);
}
