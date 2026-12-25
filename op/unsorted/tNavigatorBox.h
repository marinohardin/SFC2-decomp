//	tNavigatorBox.h: name from the RTTI; original file unknown.

#ifndef tNavigatorBox_h
#define tNavigatorBox_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

// HYPOTHESIS: a tControl and, at +0xe4, a tVisNotifiee; only the members the functions here need.
class tNavigatorBox : public tControl, public tVisNotifiee
{
public:
	virtual ~tNavigatorBox();
	virtual void vfunction37( tAsset *asset );	// 0x00689260
	tNavigatorBox *scalar_deleting_destructor( unsigned char flags );
};

#endif	// tNavigatorBox_h
