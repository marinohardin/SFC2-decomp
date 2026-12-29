#include "unsorted/tEntityControlShip_Creator.h"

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
void* tEntityControlShip_Creator::vfunction1(void* entity)
{
	return new tEntityControlShip((tEntity*)entity);
}

// FUNCTION: STARFLEETOP 0x004234ad
char* tEntityControlShip_Creator::vfunction2()
{
	return g_0083cbb8;
}

// FUNCTION: STARFLEETOP 0x004234b3 ??_GtEntityControlShip_Creator@@UAEPAXI@Z
