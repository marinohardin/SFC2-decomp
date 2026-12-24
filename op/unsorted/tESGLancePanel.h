//	tESGLancePanel.h: tESGLancePanel, moved from tESGLancePanel.cpp for 0x0048f689.

#ifndef tESGLancePanel_h
#define tESGLancePanel_h 1

#include "unsorted/tArea6Panel.h"

// vtable 0x007a06e4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004913c2).
class tESGLancePanel : public tArea6Panel
{
public:
	tESGLancePanel( tBaseWeapon *weapon );				// 0x00491324
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
};

#endif // tESGLancePanel_h
