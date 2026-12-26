//	tCommandTacticSnipe.h: tCommandTacticSnipe, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandTacticSnipe_h
#define tCommandTacticSnipe_h 1

#include "unsorted/tShipCommand.h"

class tCommandTacticSnipe : public tShipCommand
{
public:
	tCommandTacticSnipe(int param_1, int param_2);
	virtual int vfunction1();               // 0x0052426f

	int field_10;                           // +0x10, the first constructor argument
};

#endif	// tCommandTacticSnipe_h
