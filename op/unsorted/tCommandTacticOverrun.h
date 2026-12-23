//	tCommandTacticOverrun.h: tCommandTacticOverrun, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCommandTacticOverrun_h
#define tCommandTacticOverrun_h 1

#include "unsorted/tShipCommand.h"

class tCommandTacticOverrun : public tShipCommand
{
public:
	tCommandTacticOverrun(int param_1, int param_2);
	virtual int vfunction1();               // 0x0052420f

	int field_10;                           // +0x10, the first constructor argument
};

#endif	// tCommandTacticOverrun_h
