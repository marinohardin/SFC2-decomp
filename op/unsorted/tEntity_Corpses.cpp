#include "unsorted/tEntity.h"

// HYPOTHESIS: derives from tEntity; only the override at slot 17 is declared.
class tEntity_Corpses : public tEntity
{
public:
	virtual int vfunction18();
};

// FUNCTION: STARFLEETOP 0x00411fcd
int tEntity_Corpses::vfunction18()
{
	return 0x15;
}
