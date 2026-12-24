//	tHeavyDisruptorPanel.h: tHeavyDisruptorPanel, moved from tHeavyDisruptorPanel.cpp for
//	0x0048f689.

#ifndef tHeavyDisruptorPanel_h
#define tHeavyDisruptorPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0664: tArea6Panel's slots 4 and 6 overridden (slot 4 0x00490e1a).
class tHeavyDisruptorPanel : public tArea6Panel
{
public:
	tHeavyDisruptorPanel( tBaseWeapon *weapon );
	virtual void vfunction5( int *p );					// slot 4, 0x00490e1a
	virtual void vfunction7();							// slot 6
};

#endif // tHeavyDisruptorPanel_h
