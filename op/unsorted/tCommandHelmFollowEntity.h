//	tCommandHelmFollowEntity.h: tCommandHelmFollowEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandHelmFollowEntity_h
#define tCommandHelmFollowEntity_h 1

#include "unsorted/tShipCommand.h"

class tCommandHelmFollowEntity : public tShipCommand
{
public:
	tCommandHelmFollowEntity(int param_1, int param_2);
	virtual int vfunction1();               // 0x00524440

	int field_10;                           // +0x10, the first constructor argument
};

#endif	// tCommandHelmFollowEntity_h
