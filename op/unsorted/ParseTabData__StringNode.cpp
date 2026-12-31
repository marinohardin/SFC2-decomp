// <new> declares operator delete throw(), so the destructor needs no exception frame.
#include <new>
#include <stdlib.h>
#include <string.h>

#include "unsorted/ParseSFCSoundTable.h"

// MATCH-ONLY: throw() keeps the constructor free of an exception frame.
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x0050e166
ParseTabData::StringNode::StringNode( unsigned long param_1, unsigned long param_2, const char *param_3 )
	: RowColNode( param_1, param_2 )
{
	field_0014 = (char *)malloc( strlen( param_3 ) + 1 );
	if ( field_0014 )
		strcpy( field_0014, param_3 );
}

// FUNCTION: STARFLEETOP 0x0050e1d7
// FUNCTION: STARFLEETOP 0x0050e1f3
ParseTabData::StringNode::~StringNode()
{
	if ( field_0014 )
		delete [] field_0014;
	field_0014 = 0;
}
