//	tMultiPhaserBPanel.h: tMultiPhaserBPanel, the area 6 panel of several B phasers.
// Evidence:  class (RTTI .?AVtMultiPhaserBPanel@@, parent tMultiplePanel, vtable 0x007a02ac;
//            original file unknown)

#ifndef tMultiPhaserBPanel_h
#define tMultiPhaserBPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a02ac: slots 4 0x0049508f, 6, 7 0x00494fba and 8 0x00495053 overridden.
class tMultiPhaserBPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiPhaserBPanel_h
