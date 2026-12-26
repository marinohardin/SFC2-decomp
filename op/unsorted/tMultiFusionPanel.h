//	tMultiFusionPanel.h: tMultiFusionPanel, the area 6 panel of several fusion beams.
// Evidence:  class (RTTI .?AVtMultiFusionPanel@@, parent tMultiplePanel, vtable 0x007a043c;
//            original file unknown)

#ifndef tMultiFusionPanel_h
#define tMultiFusionPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a043c: slots 4 0x004941d7, 6, 7 0x004940c1 and 8 0x00494175 overridden.
class tMultiFusionPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiFusionPanel_h
