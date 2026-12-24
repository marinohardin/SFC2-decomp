//	tFusionPanel.h: tFusionPanel, moved from tFusionPanel.cpp for 0x0048f689.

#ifndef tFusionPanel_h
#define tFusionPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a05a4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004903b3).
class tFusionPanel : public tArea6Panel
{
public:
	tFusionPanel( tBaseWeapon *weapon );				// 0x004902ed
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

#endif // tFusionPanel_h
