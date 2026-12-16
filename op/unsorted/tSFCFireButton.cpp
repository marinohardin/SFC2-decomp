//	tSFCFireButton.cpp: tSFCFireButton (original file unknown).

#include "unsorted/tSFCFireButton.h"

// FUNCTION: STARFLEETOP 0x004ca9e3
void tSFCFireButton::vfunction43( tPoint pt )
{
	tPushBtnBase::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004caa09
void tSFCFireButton::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int current = field_70;
	if ( ( current == 0 ) == ( vfunction50() == true ) )
	{
		field_70 = 1 - current;
		// MATCH-ONLY: read through std::vector's operator[] (the same layout); indexing m_first
		// directly loads it before the store to field_70, where the original loads it after.
		fn_006849d0( (int)(*(std::vector<void*> *)&field_140.field_08)[ field_70 ] );
	}
}
