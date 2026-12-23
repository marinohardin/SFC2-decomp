//	tBasicSoundFileZip.cpp: tBasicSoundFileZip.

#include "Tiger/tbasicfile.h"

// HYPOTHESIS: only the file member the destructor releases is declared; its name is not known.
// HYPOTHESIS: the exe's destructor stores the vtable of tBasicFileZipNamespace::tBasicFileZip
// (0x007b6904), so this may be that class's destructor under another symbol.
class tBasicSoundFileZip : public tBasicFile
{
protected:
	virtual				~tBasicSoundFileZip( void );

	tBasicFile			*field_4;
};

// FUNCTION: STARFLEETOP 0x006285b0
tBasicSoundFileZip::~tBasicSoundFileZip( void )
{
	if ( field_4 )
	{
		field_4->mClose();
		delete field_4;
	}
}
