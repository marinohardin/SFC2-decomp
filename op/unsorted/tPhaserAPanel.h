//	tPhaserAPanel.h: tPhaserAPanel, moved from tPhaserAPanel.cpp for 0x0048f689.

#ifndef tPhaserAPanel_h
#define tPhaserAPanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a06a4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004910d0).
class tPhaserAPanel : public tArea6Panel
{
public:
	tPhaserAPanel( tBaseWeapon *weapon );				// 0x00491032
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

#endif // tPhaserAPanel_h
