//	tAFPlayInfo.cpp: the play information accessors.

#include "Tiger/tbasic.h"
#include "Tiger/tsndmgr.h"

// FUNCTION: STARFLEETOP 0x0066bce0
double	tAFPlayInfo::mGetMinimumDelay( void )
{
	return field_0xa0;
}

// FUNCTION: STARFLEETOP 0x0066bcf0
void	tAFPlayInfo::mSetMinimumDelay( double delay )
{
	field_0xa0 = delay;
}

// FUNCTION: STARFLEETOP 0x0066bd10
double	tAFPlayInfo::mGetMaximumDelay( void )
{
	return field_0xa8;
}

// FUNCTION: STARFLEETOP 0x0066bd20
void	tAFPlayInfo::mSetMaximumDelay( double delay )
{
	field_0xa8 = delay;
}

// FUNCTION: STARFLEETOP 0x0066bd40
unsigned char	tAFPlayInfo::mAreWeDolby( void )
{
	return field_0xc0;
}

// FUNCTION: STARFLEETOP 0x0066bd50
unsigned char	tAFPlayInfo::mAreWe3D( void )
{
	return field_0xc1;
}

// FUNCTION: STARFLEETOP 0x0066bd60
void	tAFPlayInfo::mIncreaseRandomCount( void )
{
	field_0xb0++;
}

// FUNCTION: STARFLEETOP 0x0066bd70
void	tAFPlayInfo::mDecreaseRandomCount( void )
{
	field_0xb0--;
}
