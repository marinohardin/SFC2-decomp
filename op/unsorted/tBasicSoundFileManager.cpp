#include "Tiger/tbasic.h"
#include "Tiger/tsndmgr.h"

// FUNCTION: STARFLEETOP 0x0066be10
void tBasicSoundFileManager::mSetGlobalVolume( long volume )
{
	field_0x730 = volume * 0.01;
	mAdjustGlobalVolume();
}
