//	tMinMaxFloat.cpp: members of tMinMaxFloat (0x004cf0c3 to 0x004cf302).
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tValueBase.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004cf0b7
void fn_004cf0b7()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004cf0c3
void tMinMaxFloat::vfunction5( float param_1 )
{
	if ( m20 != param_1 )
	{
		float old = m20;
		m20 = param_1;
		if ( param_1 > m1c )
			vfunction4( param_1 );
		if ( m18 < m20 )
			vfunction3( m20 );
		if ( old + 1e-05f <= m20 || old - 1e-05f >= m20 )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf148
void tMinMaxFloat::vfunction4( float param_1 )
{
	if ( m1c != param_1 )
	{
		float old = m1c;
		m1c = param_1;
		if ( param_1 < m20 )
			vfunction5( param_1 );
		if ( m1c < m18 )
			vfunction3( m1c );
		if ( old + 1e-05f <= m1c || old - 1e-05f >= m1c )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf1cd
void tMinMaxFloat::vfunction3( float param_1 )
{
	if ( param_1 != m18 )
	{
		float old = m18;
		m18 = param_1;
		if ( param_1 > m1c )
			m18 = m1c;
		if ( m18 < m20 )
			m18 = m20;
		if ( old + 1e-05f <= m18 || old - 1e-05f >= m18 )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf236
void tMinMaxFloat::vfunction6( float param_1, float param_2 )
{
	if ( param_1 <= param_2 && ( m20 != param_1 || m1c != param_2 ) )
	{
		float oldMin = m20;
		float oldMax = m1c;
		m20 = param_1;
		m1c = param_2;
		if ( m18 < param_1 )
			vfunction3( param_1 );
		if ( m1c < m18 )
			vfunction3( m1c );
		if ( oldMin + 1e-05f <= m20 || oldMin - 1e-05f >= m20 ||
			 oldMax + 1e-05f <= m1c || oldMax - 1e-05f >= m1c )
			fn_006712c0( 3, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cf302
void tMinMaxFloat::vfunction7( float param_1 )
{
	vfunction3( m18 + param_1 );
}
