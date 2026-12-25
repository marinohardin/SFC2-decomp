#define TBASICFILE_OWN_UNIT	// MATCH-ONLY: see Tiger/tbasicfile.h
#include "unsorted/tShuttleConversionBase.h"
#include "Tiger/tbasicfile.h"

// FUNCTION: STARFLEETOP 0x0050b98a
unsigned char tBasicFile::fn_0050b98a( void *buffer, unsigned long size,
									   void (*callback)( void *, unsigned long ), void *data )
{
	if( callback )
		callback( data, 0 );
	return 0;
}

// The address lies among tBasicFile's functions, outside tShuttleConversionBase.cpp's range.
// FUNCTION: STARFLEETOP 0x0050b9a2
char tShuttleConversionBase::vfunction7()
{
	return field_14;
}

// MATCH-ONLY: exists only to make this unit emit the destructor's copies (0x0050ba24); not a
// function of the original.
#pragma inline_depth( 0 )	// MATCH-ONLY: the call keeps the destructor's out-of-line copy
void fn_emit_0050ba24( tBasicFile *file )
{
	file->tBasicFile::~tBasicFile();
}
#pragma inline_depth()
