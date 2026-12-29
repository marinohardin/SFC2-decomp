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
	virtual tObjBase *vfunction5( tObjBase *child );	// 0x00688a40
	virtual tObjBase *vfunction6( tObjBase *child, char flag );	// 0x00688b30
	virtual void vfunction8( const tRect *area );	// 0x00688880
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x006889b0
	virtual void vfunction32( const tRect *area );	// 0x00688900
	virtual void vfunction33( tRect *area );	// 0x00688990
	virtual tRect vfunction34( tRect r );	// 0x00688b60
	virtual void vfunction37( tAsset *asset );	// 0x00688730
	// HYPOTHESIS: true for the names "scrollx" and "scrolly"; it sits where the vftable's slot 25
	// does, but tObjBase declares that slot without the argument.
	int fn_00688bb0( const tString &name );
	// HYPOTHESIS: moves the content to minus the value for the names "scrollx" and "scrolly", false
	// for any other; it sits where the vftable's slot 26 does, which tObjBase declares without
	// arguments.
	bool fn_00688bf0( const tString &name, int value );
	// HYPOTHESIS: the read counterpart of 0x00688bf0: gives minus the offset for the names "scrollx"
	// and "scrolly", zero and false for any other.
	bool fn_00688c80( const tString &name, int *value );
	virtual void fn_00671820( tNotifiee *notifiee, tString &name );	// 0x00688cf0, tConnector's slot 1
	// HYPOTHESIS: members of tScrollBox. tScrollRange calls 0x006884a0 when its value changes;
	// 0x006884c0 returns the position the children are offset by; 0x006883e0 takes a new position.
	void fn_006884a0();
	// HYPOTHESIS: tScrollNotifier (0x00688270) calls these two when its position changes, the first
	// with the distance moved.
	void fn_00688470( short dx, short dy );
	void fn_00688630();
	tPoint fn_006884c0();
	void fn_006883e0( short x, short y );
	// HYPOTHESIS: passes the position and the content's size on to the notifier at +0x10c.
	void fn_00688410( short x, short y, short width, short height );
	// HYPOTHESIS: moves the content by the distance given.
	void fn_00688440( short dx, short dy );
	// HYPOTHESIS: makes the object of an id, places it below the content and adds it.
	tVisObject *fn_00688aa0( int id );

	tScrollNotifier field_10C;
	tScrollRange field_138;
	tScrollRange field_164;
};

#endif	// tScrollBox_h
