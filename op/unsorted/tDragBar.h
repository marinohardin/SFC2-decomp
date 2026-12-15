//	tDragBar.h: tDragBar, the slider control, and the base of the setting bars.
// Evidence:  class (RTTI: tDragBar is a tControl and a tVisNotifiee, tNotifiee; vftable
// 0x007a23e4, 57 slots, and 0x007a24cc, 2 slots, for the tVisNotifiee part at +0xe4;
// constructor 0x004c07d8, destructor 0x004c09c8, deleting destructor 0x004c09ac; derived classes
// tGameSpeedBar, tScrollSpeedBar, tTurnRateBar, tChargeRateBar, tAmbientLightBar, tSoundVolBar,
// tShipSpeedBar, tMusicVolBar and tVoiceVolBar; original file unknown). Object size 0x124 (the
// factory at 0x004c07a2 allocates it).

#ifndef tDragBar_h
#define tDragBar_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

class tDragBar : public tControl, public tVisNotifiee
{
public:
	tDragBar();	// 0x004c07d8
	virtual ~tDragBar();	// 0x004c09c8

	// Overrides of tControl's slots: 20 (0x004c09a1: returns the value at +0x114 as an integer),
	// 37 (0x004c0993) and 43 (0x004bfaab).
	virtual int vfunction20();	// 0x004c09a1
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction43( tPoint pt );
	// The slots past tControl's 47.
	virtual void vfunction48();	// 0x004bfc74
	virtual void vfunction49();	// 0x004bf971
	virtual void vfunction50();	// 0x004bf915
	// 0x004bfa5b: sets the value at +0x114, held between field_118 and field_11c.
	virtual void vfunction51( float value );
	virtual void vfunction52();	// 0x004bd431, shared
	virtual void vfunction53();	// 0x004c098b: calls slot 48
	virtual void vfunction54();	// 0x004c098b as well
	// 0x004bfb4f: calls slot 51 with the value given, then acts on the change of +0x114.
	virtual void vfunction55( float value );
	virtual void vfunction56( float value );	// 0x004bfbb8: compares the value with field_11c
	virtual void vfunction57( float value );	// 0x004bfc16: compares the value with field_118

	// 0x004bfd72: tNotifiee's slot, slot 0 of the second vftable (0x007a24cc); the codes are
	// 1 to 3. It hides tVisObject's vfunction1, which takes another type.
	virtual void vfunction1( long param_1 );
	// HYPOTHESIS: a member of tDragBar (slot 37 leaves ecx as it got it and passes the asset
	// and 0); the second argument's type and meaning are not known.
	void fn_004bfde4( tAsset *asset, int param_3 );

	float field_114;	// the value; the constructor clears it
	float field_118;	// HYPOTHESIS: the lowest value; the constructor clears it
	float field_11c;	// HYPOTHESIS: the highest value; the constructor clears it
	// HYPOTHESIS: selects the horizontal axis when nonzero (slot 49, 0x004bf971, tests its byte);
	// the constructor does not set it.
	unsigned char field_120;
};

typedef char tDragBar_size_is_0x124[ sizeof( tDragBar ) == 0x124 ? 1 : -1 ];

#endif	// tDragBar_h
