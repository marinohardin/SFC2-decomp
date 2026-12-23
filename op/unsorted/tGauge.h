//	tGauge.h: tGauge, the bar that shows a value between two others.
// Evidence:  class (RTTI: tGauge is a tGenericRect and a tVisNotifiee, tNotifiee; vftable
// 0x007a32fc, and 0x007a33a8 for the tVisNotifiee part at +0x64; constructor 0x004c3e89,
// deleting destructor 0x004c3f72; derived class tVertGauge; original file unknown). Object size
// 0xac (the factory at 0x004c3dc9 allocates it).

#ifndef tGauge_h
#define tGauge_h 1

#include "unsorted/tGenericRect.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

class tGauge : public tGenericRect, public tVisNotifiee
{
public:
	tGauge();	// 0x004c3e89
	virtual ~tGauge();
	virtual void vfunction1( long param_1 );	// 0x004c3ffe (tNotifiee's)
	virtual void vfunction8( const tRect *area );	// 0x004c423c
	// HYPOTHESIS: 0x004c2bdc sets a fleet entry's gauges with 1.0 and then 0.0 through these.
	void fn_004c40f4(float f);
	void fn_004c4162(float f);
	// HYPOTHESIS: 0x004c3a36 sets a gauge's value through vfunction41 and refreshes it
	// through vfunction42.
	// Slot 20 (0x004c3e46) returns +0x94 as an int.
	virtual int vfunction20();
	virtual void vfunction22();
	virtual void *vfunction23();
	// vfunction24: tObjBase
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	// vfunction28: tObjBase
	// vfunction29: tObjBase
	virtual void vfunction30();
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	virtual void vfunction32( const tRect *area );
	virtual void vfunction33( tRect *area );
	virtual tRect vfunction34( tRect r );
	virtual void vfunction35( c_tObjBase_Field10 *target );
	virtual bool vfunction36( int x, int y );
	virtual void vfunction37( tAsset *asset );	// 0x004c4347
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41(float f);	// 0x004c41d0
	virtual void vfunction42();	// 0x004c4088

	// The constructor clears the three floats and the byte and word after them, and sets +0xa8 to
	// 0x80037000. HYPOTHESIS: the value and its two limits, a flag, and a colour.
	float field_94;
	float field_98;
	float field_9c;
	unsigned char field_a0;
	// HYPOTHESIS: set when the bar grows to the right, clear when it grows upwards (0x004c423c);
	// +0xa4 is the bar's full length in pixels.
	unsigned char field_a1;
	int field_a4;
	int field_a8;
};

typedef char tGauge_size_is_0xac[ sizeof( tGauge ) == 0xac ? 1 : -1 ];

#endif	// tGauge_h
