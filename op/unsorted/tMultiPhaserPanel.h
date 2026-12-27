//	tMultiPhaserPanel.h: tMultiPhaserPanel, the area 6 panel of several phasers.
// Evidence:  class (RTTI .?AVtMultiPhaserPanel@@, parent tMultiplePanel, vtable 0x007a02d4;
//            original file unknown)

#ifndef tMultiPhaserPanel_h
#define tMultiPhaserPanel_h 1

#include "unsorted/tMultiplePanel.h"

class tMultiPhaserPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8, 0x0049467d
};

#endif // tMultiPhaserPanel_h
