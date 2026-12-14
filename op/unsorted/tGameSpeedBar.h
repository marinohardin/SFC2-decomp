//	tGameSpeedBar.h: tGameSpeedBar, the drag bar that sets the game speed.
// Evidence:  class (RTTI: tGameSpeedBar is a tDragBar; vftable 0x007a278c, and 0x007a2780 for
// the tVisNotifiee part at +0xe4; constructor 0x004c0c5f, destructor 0x004c0d44, deleting
// destructor 0x004c0d28; original file unknown). Object size 0x140 (the factory at 0x004c0c2a
// allocates it).

#ifndef tGameSpeedBar_h
#define tGameSpeedBar_h 1

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"	// tValue<long>

class tGameSpeedBar : public tDragBar
{
public:
	tGameSpeedBar();	// 0x004c0c5f
	virtual ~tGameSpeedBar();	// 0x004c0d44

	virtual void vfunction37( tAsset *asset );	// 0x004c02c1
	virtual void vfunction49();	// 0x004c025f
	virtual void vfunction55( float value );	// 0x004c0360

	// A tValue<long> (vftable 0x0079955c; built by 0x00436633): the constructor registers it
	// with 0x004d35ac, the destructor takes it back with 0x00671520 and 0x004d35bf.
	tValue< long > field_124;
};

typedef char tGameSpeedBar_size_is_0x140[ sizeof( tGameSpeedBar ) == 0x140 ? 1 : -1 ];

#endif	// tGameSpeedBar_h
