//	tPushToggle.cpp: tPushToggle (original file unknown).

#include "unsorted/tControl.h"
#include "unsorted/tPushToggle.h"

// FUNCTION: STARFLEETOP 0x004c8f92
void tPushToggle::fn_004c8f92()
{
	// MATCH-ONLY: the cast; RTTI makes tButton a tControl, but tValueBtn.h declares it on
	// tVisObject, so the state flags and slot 41 (vfunction42) are reached through tControl.
	tControl *control = (tControl *)(tVisObject *)this;
	control->field_68 |= 4;
	control->vfunction42();
}

// FUNCTION: STARFLEETOP 0x004c8f9e
void tPushToggle::fn_004c8f9e()
{
	tControl *control = (tControl *)(tVisObject *)this;
	control->field_e0 &= ~4;
	control->field_68 &= ~4;
	control->vfunction42();
}

// FUNCTION: STARFLEETOP 0x004c8fb1
// FUNCTION: STARFLEETOP 0x004c8fcd
tPushToggle::~tPushToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c9015
void tPushToggle::vfunction42()
{
	// MATCH-ONLY: the casts, as above.
	tControl *control = (tControl *)(tVisObject *)this;
	control->tControl::vfunction42();
	void *image = 0;
	if ( control->field_68 & 0x14 )
	{
		// HYPOTHESIS: the sprite control's vectors of images, read as in tSFCFireButton.
		int count = (*(std::vector<void*> *)&field_144.field_28).size();
		if ( count && control->field_70 < count && control->field_70 >= 0 )
			image = (*(std::vector<void*> *)&field_144.field_28)[ control->field_70 ];
	}
	if ( !image )
	{
		int count = (*(std::vector<void*> *)&field_144.field_08).size();
		if ( !count )
			return;
		if ( control->field_70 < count && control->field_70 >= 0 )
			image = (*(std::vector<void*> *)&field_144.field_08)[ control->field_70 ];
		else
			image = (*(std::vector<void*> *)&field_144.field_08)[ 0 ];
		if ( !image )
			return;
	}
	fn_006849d0( (int)image );
}

// FUNCTION: STARFLEETOP 0x004c91b0
void tPushToggle::vfunction8( const tRect *area )
{
	tValueBtn::vfunction8( area );
	// MATCH-ONLY: the cast, as above.
	field_17c.fn_004cca05( field_14, area, &field_34, ((tControl *)(tVisObject *)this)->field_70 );
}
