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

// FUNCTION: STARFLEETOP 0x0066bd80
unsigned long	tAFPlayInfo::mGetActualAudioFileIndex( void )
{
	return field_0xb4;
}

// FUNCTION: STARFLEETOP 0x0066bd90
unsigned long	tAFPlayInfo::mGetActualChannelGroupIndex( void )
{
	return field_0xb8;
}

// FUNCTION: STARFLEETOP 0x0066bda0
void	tAFPlayInfo::mSetActualAudioFileIndex( unsigned long index )
{
	field_0xb4 = index;
}

// FUNCTION: STARFLEETOP 0x0066bdb0
void	tAFPlayInfo::mSetActualChannelGroupIndex( unsigned long index )
{
	field_0xb8 = index;
}

// FUNCTION: STARFLEETOP 0x0066bdc0
long	tAFPlayInfo::mGetNumberOfClasses( void )
{
	return field_0xd4;
}

// FUNCTION: STARFLEETOP 0x0066bdd0
long *	tAFPlayInfo::mGetClasses( void )
{
	return field_0xc4;
}

// FUNCTION: STARFLEETOP 0x0066bde0
long	tAFPlayInfo::mGetNextInSequence( void )
{
	return field_0xbc;
}
