//	tHeavyPhotonPanel.h: tHeavyPhotonPanel, moved from tHeavyPhotonPanel.cpp for 0x0048f689.

#ifndef tHeavyPhotonPanel_h
#define tHeavyPhotonPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0644: tArea6Panel's slots 4 and 6 overridden (slot 4 0x00490c03).
class tHeavyPhotonPanel : public tArea6Panel
{
public:
	tHeavyPhotonPanel( tBaseWeapon *weapon );			// 0x00490b3d
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

#endif // tHeavyPhotonPanel_h
