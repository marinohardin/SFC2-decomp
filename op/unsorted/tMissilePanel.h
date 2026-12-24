//	tMissilePanel.h: tMissilePanel, moved from tMissilePanel.cpp for 0x0048f689.

#ifndef tMissilePanel_h
#define tMissilePanel_h 1

#include "unsorted/tArea6Panel.h"

class tDroneRack;

// vtable 0x007a05e4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004908a3). The weapon
// at +4 is a drone rack here, whose long at +0x474 is the one read.
class tMissilePanel : public tArea6Panel
{
public:
	tMissilePanel( tDroneRack *rack );					// 0x004906f8
	virtual void vfunction5( int *p );					// slot 4, 0x004908a3
	virtual void vfunction7();							// slot 6
};

#endif // tMissilePanel_h
