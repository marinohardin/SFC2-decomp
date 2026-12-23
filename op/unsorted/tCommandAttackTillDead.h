//	tCommandAttackTillDead.h: tCommandAttackTillDead, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandAttackTillDead_h
#define tCommandAttackTillDead_h 1

#include "unsorted/tShipCommand.h"

class tCommandAttackTillDead : public tShipCommand
{
public:
	tCommandAttackTillDead(int param_1, int param_2);
	virtual int vfunction1();               // 0x005242cf

	int field_10;                           // +0x10, the first constructor argument
};

#endif	// tCommandAttackTillDead_h
