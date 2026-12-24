//	tBasicSoundFileZip.cpp: tBasicFileZip's destructor.
//
//	The SDK library has this body under two names, tBasicSoundFileZip's and tBasicFileZip's. The
//	exe's stores the vftable 0x007b6904, which its type information gives to
//	tBasicFileZipNamespace::tBasicFileZip, and that class's deleting destructor (0x00628590) calls it.

#include "Tiger/tbasicfilezip.h"

namespace tBasicFileZipNamespace
{

// FUNCTION: STARFLEETOP 0x006285b0
tBasicFileZip::~tBasicFileZip( void )
{
	if ( field_4 )
	{
		field_4->mClose();
		delete field_4;
	}
}

}
