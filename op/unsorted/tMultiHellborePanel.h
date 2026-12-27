//	tMultiHellborePanel.h: tMultiHellborePanel, the area 6 panel of several hellbores.
// Evidence:  class (RTTI .?AVtMultiHellborePanel@@, parent tMultiplePanel, vtable 0x007a03c4;
//            original file unknown)

#ifndef tMultiHellborePanel_h
#define tMultiHellborePanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a03c4: slots 4 0x004944a5, 6, 7 0x0049437e and 8 0x00494443 overridden.
class tMultiHellborePanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiHellborePanel_h
