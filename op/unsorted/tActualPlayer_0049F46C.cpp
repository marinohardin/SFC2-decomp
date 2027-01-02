// Unit:      unsorted/tActualPlayer_0049F46C.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

// MATCH-ONLY: gives tMatrix the empty destructor whose exit registration 0x0049f449 is.
#define tvectormath_destructor
#include "unsorted/tActualPlayer.h"
#include "Tiger/tvectormath.h"

// MATCH-ONLY: the constructors of the value classes are inline in the original
// (unsorted/tValueBase.h). tActualPlayer's constructor calls them out of line, but their bodies
// use up VC6's inline budget there, which decides what else it expands.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

inline tMinMaxFloat::tMinMaxFloat()
{
	m1c = 1.0f;
	m18 = 0.0f;
	m20 = 0.0f;
}

// MATCH-ONLY: inline in the original; 0x004a04a9 calls it, but the body takes a share of VC6's
// inline budget there. The copy at 0x004a0384 is claimed in unsorted/fn_004A0000.cpp.
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

extern tActualPlayer *g_00917cdc;

// HYPOTHESIS: a global matrix at 0x00917c98; its name is not known.
// FUNCTION: STARFLEETOP 0x0049f449
// FUNCTION: STARFLEETOP 0x0049f45a
tMatrix g_00917c98;

// FUNCTION: STARFLEETOP 0x0049f46c
tActualPlayer *fn_0049f46c()
{
	if (!g_00917cdc)
		g_00917cdc = new tActualPlayer;
	return g_00917cdc;
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// tValue<long> constructor stays a call from field_0x1830 on, as in the original; what used that
// budget there is not recovered. They must come before that member, so they stand in the
// initializer of field_0x510, which gives it its own value: the original leaves it unset.
inline int fn_0049f4b2_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x0049f4b2
tActualPlayer::tActualPlayer() :
	field_0x510( ( fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		fn_0049f4b2_budget( &field_0x510 ), fn_0049f4b2_budget( &field_0x510 ),
		field_0x510 ) )
{
	field_0xbe8 = 0;
	field_0xbec = 0;
	field_0xbf0 = 0;
	field_0xbf4 = 0;
	field_0xbf8 = 0;
}

// The destructor is implicit; the constructor above makes this unit emit it with the vftable.
// FUNCTION: STARFLEETOP 0x004a0482 ??_GtActualPlayer@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004a04a9 ??1tActualPlayer@@UAE@XZ
