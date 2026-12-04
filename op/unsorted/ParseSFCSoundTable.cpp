#include <new>

#include "unsorted/ParseSFCSoundTable.h"

// FUNCTION: STARFLEETOP 0x0050e670
ParseSFCSoundTable::~ParseSFCSoundTable()
{
	if ( field_001c )
		delete field_001c;
	field_001c = 0;
	if ( field_0024 )
		delete field_0024;
	field_0024 = 0;
}

// FUNCTION: STARFLEETOP 0x0050e6a6
void ParseSFCSoundTable::vfunction1( const char *param_1 )
{
	ParseTabData::vfunction1( param_1 );
}

// FUNCTION: STARFLEETOP 0x0050e84e
char *ParseSFCSoundTable::fn_0050e84e( unsigned long param_1, long param_2 )
{
	if ( param_1 < field_0020 )
	{
		for ( char *node = ( (char **)field_001c )[param_1]; node; node = *(char **)( node + 0x8 ) )
		{
			if ( *(long *)( node + 0x10 ) == param_2 )
				return node;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e874
const char *ParseSFCSoundTable::vfunction11( long param_1 )
{
	char *node = fn_0050e84e( param_1, 2 );
	if ( node )
		return *(const char **)( node + 0x14 );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e88d
long ParseSFCSoundTable::vfunction12( long param_1 )
{
	char *node = fn_0050e84e( param_1, 0 );
	if ( node )
		return *(long *)( node + 0x14 );
	return 0;
}
