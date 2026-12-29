//	tEntityControlShip_Creator.h
// Evidence:  class (RTTI)

#ifndef tEntityControlShip_Creator_h
#define tEntityControlShip_Creator_h 1

#include "unsorted/tControlMgr__tEntityControlCreator.h"
#include "unsorted/tEntityControlShip.h"

// HYPOTHESIS: a creator of ship controllers (base from the destructor's jump); the parameter and
// return types are the base's.
class tEntityControlShip_Creator : public tControlMgr::tEntityControlCreator
{
public:
	tEntityControlShip_Creator();
	virtual void* vfunction1(void* entity);
	virtual char* vfunction2();
};

#endif	// tEntityControlShip_Creator_h
