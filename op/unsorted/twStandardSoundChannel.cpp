#include "Tiger/twSound.h"

// FUNCTION: STARFLEETOP 0x00646ba0
LPDIRECTSOUNDBUFFER twStandardSoundChannel::mGetfDSBuffer( void )
{
	return fSoundBuffer;
}

// FUNCTION: STARFLEETOP 0x00646bb0
// FUNCTION: STARFLEETOP 0x00646bd0
twStandardSoundChannel::~twStandardSoundChannel( void )
{
	mSetUpdateMode( (eSoundChannelUpdateMode)5 );
	mDone();
}
