//	tMultiDisruptorPanel.h: tMultiDisruptorPanel, the area 6 panel of several disruptors.
// Evidence:  class (RTTI .?AVtMultiDisruptorPanel@@, parent tMultiplePanel, vtable 0x007a04b4;
//            original file unknown)

#ifndef tMultiDisruptorPanel_h
#define tMultiDisruptorPanel_h 1

#include "unsorted/tMultiplePanel.h"

// vtable 0x007a04b4: tMultiplePanel's slots 4, 6, 7 and 8 overridden.
class tMultiDisruptorPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// 0x00493b19
	virtual void vfunction7();							// 0x00493af5
	virtual void vfunction8();							// 0x00493a24
	virtual tBaseWeapon* vfunction9( int param_1 );	// 0x00493abe
};

#endif // tMultiDisruptorPanel_h
