#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

#include "dmp3d/common/stream_basicfile.h"

// FUNCTION: STARFLEETOP 0x006a2ec0
tErrInfo::tErrInfo( const char *file, int line, const char *format, ... )
{
	va_list	args;

	sprintf( location, "Line: %5d, Module: %s\n", line, file );
	va_start( args, format );
	vsprintf( message, format, args );
	va_end( args );
}

// FUNCTION: STARFLEETOP 0x006a2f00
void *_dmpMalloc( unsigned int size )
{
	return malloc( size );
}

// FUNCTION: STARFLEETOP 0x006a2f10
void _dmpFree( void *p )
{
	operator delete( p );
}
