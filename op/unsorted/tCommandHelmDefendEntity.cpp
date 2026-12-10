//	tCommandHelmDefendEntity.cpp: tCommandHelmDefendEntity, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"

class tCommandHelmDefendEntity : public tShipCommand
{
public:
	// 0x005246f8, called out of line by the clone.
	// HYPOTHESIS: it may be the compiler's own; the members it copies are not recovered.
	tCommandHelmDefendEntity(const tCommandHelmDefendEntity &param_1);
	virtual int vfunction1();               // 0x005246c1, clones the command

	char pad10[0x10];                       // +0x10, the clone allocates 0x20 bytes
};

// FUNCTION: STARFLEETOP 0x005246c1
int tCommandHelmDefendEntity::vfunction1()
{
	return (int)new tCommandHelmDefendEntity(*this);
}
