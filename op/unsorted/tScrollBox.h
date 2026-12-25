//	tScrollBox.h: name from the RTTI; original file unknown.

#ifndef tScrollBox_h
#define tScrollBox_h 1

#include "unsorted/tControl.h"
#include "unsorted/tConnector.h"
#include "unsorted/tScrollNotifier.h"
#include "unsorted/tScrollRange.h"

// The destructor (0x006874c0) stores two vftables, 0x007b7ff4 and 0x007b80b4 for the tConnector
// at +0xe4, destroys the three members and expands tControl's destructor.
// HYPOTHESIS: only the members the destructors need. The last two store tValueBase's vftable
// (0x00799570) when destroyed; that they are tScrollRange objects is a guess.
class tScrollBox : public tControl, public tConnector
{
public:
	virtual ~tScrollBox();
	tScrollBox *scalar_deleting_destructor( unsigned char flags );

	tScrollNotifier field_10C;
	tScrollRange field_138;
	tScrollRange field_164;
};

#endif	// tScrollBox_h
