//	tSFCFireButton.cpp: tSFCFireButton (original file unknown).

#include "unsorted/tSFCFireButton.h"

// HYPOTHESIS: a global flag, the value of slot 50 while field_181 is clear.
extern bool g_009254f6;

// FUNCTION: STARFLEETOP 0x004ca9e3
void tSFCFireButton::vfunction43( tPoint pt )
{
	tPushBtnBase::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004ca9ff
void fn_004ca9ff( int param_1 )
{
	// MATCH-ONLY: the callers pass an int and the low byte is stored as it is; a plain assignment
	// to the bool would normalise it.
	*(char *)&g_009254f6 = (char)param_1;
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

// FUNCTION: STARFLEETOP 0x004caa57
tSFCFireButton *fn_004caa57()
{
	return new tSFCFireButton;
}

// FUNCTION: STARFLEETOP 0x004caa8c
tSFCFireButton::tSFCFireButton()
{
	field_40 |= 8;
	field_181 = false;
	field_190 = false;
	field_180 = 1;
	field_188 = 0.0;
}

// FUNCTION: STARFLEETOP 0x004caac9
void tSFCFireButton::vfunction48( bool value )
{
	field_190 = value;
}

// FUNCTION: STARFLEETOP 0x004caad6
void tSFCFireButton::vfunction49( bool value )
{
	field_181 = value != 0;
}

// FUNCTION: STARFLEETOP 0x004caae7
bool tSFCFireButton::vfunction50()
{
	if( field_181 )
	{
		return field_190;
	}
	return g_009254f6;
}

// MATCH-ONLY: Only the vftable stores and destruction of the base subobjects remain.
// FUNCTION: STARFLEETOP 0x004caafd
// FUNCTION: STARFLEETOP 0x004cab19
tSFCFireButton::~tSFCFireButton()
{
}

// The adjustor thunk of the deleting destructor, in another base's vftable.
// FUNCTION: STARFLEETOP 0x004cad54 ??_EtSFCFireButton@@WBBA@AEPAXI@Z
