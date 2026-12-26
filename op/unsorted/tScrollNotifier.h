//	tScrollNotifier.h: name from the RTTI; original file unknown.

#ifndef tScrollNotifier_h
#define tScrollNotifier_h 1

#include "unsorted/tValueBase.h"
#include "unsorted/tVisObject.h"	// tPoint

class tScrollBox;

// HYPOTHESIS: a tNotifier; only the members the functions written so far need.
class tScrollNotifier : public tNotifier
{
public:
	tScrollNotifier();
	virtual ~tScrollNotifier();
	tScrollNotifier *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: called by the constructor with no argument.
	void fn_00688240();
	// HYPOTHESIS: a member of tScrollNotifier: it moves the position at +0x18 inside the limits,
	// tells the notifiees and has the box at +0x28 follow.
	void fn_00688270( short x, short y, bool param_3 );
	// HYPOTHESIS: sets the position and the content's size from four values and tells the notifiees.
	void fn_00688350( short x, short y, short width, short height );

	// HYPOTHESIS: tScrollBox's next member starts 0x2c bytes after its tScrollNotifier
	// (0x006874c0); what fills the rest is not known.
	// HYPOTHESIS: a position that tScrollBox (0x00688a40) adds to a child's.
	short m18;
	short m1a;
	// HYPOTHESIS: an inline read of both as a point; 0x00688bf0 goes through a temporary.
	tPoint get_m18() const { return tPoint( m18, m1a ); }
	// HYPOTHESIS: the width and height of the content (0x00688270 keeps the position inside them).
	tPoint m1c;
	// HYPOTHESIS: an inline read; 0x00688270 goes through a temporary.
	tPoint get_m1c() const { return tPoint( m1c.x, m1c.y ); }
	// HYPOTHESIS: the width and height of the box's rectangle, and the box; tScrollBox
	// (0x00688730) sets all three.
	tPoint m20;
	bool m24;	// HYPOTHESIS: set while 0x00688270 tells the others, so that it does not run again
	tScrollBox *m28;
};

#endif	// tScrollNotifier_h
