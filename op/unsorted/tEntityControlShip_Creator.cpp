#include "unsorted/tControlMgr__tEntityControlCreator.h"
#include "unsorted/tEntityControlShip.h"

// HYPOTHESIS: a creator of ship controllers (base from the destructor's jump); vfunction3 fills
// the base's second slot under another name, and the return types are guesses.
class tEntityControlShip_Creator : public tControlMgr::tEntityControlCreator
{
public:
	tEntityControlShip_Creator();
	tEntityControlShip* fn_00423476(tEntity* entity);
	virtual char* vfunction3();
};

extern char g_0083cbb8[];

// The class declares no destructor, so 0x0042345f and 0x004234b3 are the compiler's own and are
// claimed by symbol.
// FUNCTION: STARFLEETOP 0x0042345f ??1tEntityControlShip_Creator@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00423464
tEntityControlShip_Creator::tEntityControlShip_Creator()
	: tControlMgr::tEntityControlCreator()
{
}

// FUNCTION: STARFLEETOP 0x00423476
tEntityControlShip* tEntityControlShip_Creator::fn_00423476(tEntity* entity)
{
	return new tEntityControlShip(entity);
}

// FUNCTION: STARFLEETOP 0x004234ad
char* tEntityControlShip_Creator::vfunction3()
{
	return g_0083cbb8;
}

// FUNCTION: STARFLEETOP 0x004234b3 ??_GtEntityControlShip_Creator@@UAEPAXI@Z
