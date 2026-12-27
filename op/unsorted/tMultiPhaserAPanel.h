//	tMultiPhaserAPanel.h: tMultiPhaserAPanel, the area 6 panel of several A phasers.
// Evidence:  class (RTTI .?AVtMultiPhaserAPanel@@, parent tMultiplePanel, vtable 0x007a02fc;
//            original file unknown)

#ifndef tMultiPhaserAPanel_h
#define tMultiPhaserAPanel_h 1

#include "unsorted/tMultiplePanel.h"

// HYPOTHESIS: slots as in tMultiPhaserBPanel: 4 0x00494ec8, 6, 7 0x00494df3 and 8 0x00494e8c
// overridden.
class tMultiPhaserAPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

#endif // tMultiPhaserAPanel_h
