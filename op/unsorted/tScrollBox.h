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
	virtual tRect vfunction34( tRect r );	// 0x00688b60
	// HYPOTHESIS: true for the names "scrollx" and "scrolly"; it sits where the vftable's slot 25
	// does, but tObjBase declares that slot without the argument.
	int fn_00688bb0( const tString &name );
	// HYPOTHESIS: members of tScrollBox. tScrollRange calls 0x006884a0 when its value changes;
	// 0x006884c0 returns the position the children are offset by.
	void fn_006884a0();
	tPoint fn_006884c0();

	tScrollNotifier field_10C;
	tScrollRange field_138;
	tScrollRange field_164;
};

#endif	// tScrollBox_h
