//	tMaulerPanel.h: tMaulerPanel, moved from tMaulerPanel.cpp for 0x0048f689, which adds the
//	constructor.

#ifndef tMaulerPanel_h
#define tMaulerPanel_h 1

#include "unsorted/tArea6Panel.h"

// HYPOTHESIS: tArea6Panel's slot 4 overridden, as in tPhaserAPanel.
class tMaulerPanel : public tArea6Panel
{
public:
	tMaulerPanel( tBaseWeapon *weapon );				// 0x00490f1d
	virtual void vfunction5( int *p );					// slot 4
};

#endif // tMaulerPanel_h
