// tgStrManager.cpp: destructor of the game's string-table manager.

#include "Tiger/tgStrMgr.h"

// FUNCTION: STARFLEETOP 0x00435b86
// FUNCTION: STARFLEETOP 0x00435b3f
tgStrManager::~tgStrManager()
{
	tgStrManager::mDone();
}
