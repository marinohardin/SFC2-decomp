//	tTractorPanel.h: tTractorPanel, moved from tTractorPanel.cpp for 0x0048f689.

#ifndef tTractorPanel_h
#define tTractorPanel_h 1

#include "unsorted/tArea6Panel.h"

class tTractorSystem;

// vtable 0x007a07a4: tArea6Panel's slots 4 (0x0049302f) and 5 overridden.
class tTractorPanel : public tArea6Panel
{
public:
	tTractorPanel( tTractorSystem *system );
	virtual void vfunction5( int *p );					// 0x0049302f
	virtual void vfunction6();							// 0x0049300d
};

#endif // tTractorPanel_h
