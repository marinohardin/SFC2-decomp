//	tCommandHelmPatrol.cpp: tCommandHelmPatrol, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

class tCommandHelmPatrol : public tShipCommand
{
public:
	// 0x00524613, called out of line by the clone.
	// HYPOTHESIS: it may be the compiler's own; the members it copies are not recovered.
	tCommandHelmPatrol(const tCommandHelmPatrol &param_1);
	virtual int vfunction1();               // 0x005245d9, clones the command

	char pad10[0x80];                       // +0x10, the clone allocates 0x90 bytes
};

// FUNCTION: STARFLEETOP 0x005245d9
int tCommandHelmPatrol::vfunction1()
{
	return (int)new tCommandHelmPatrol(*this);
}
