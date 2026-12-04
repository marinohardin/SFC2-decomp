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

// MATCH-ONLY: the original builds the answer for a found node as a full-width 0 or 1 and the
// answer for a missing node as a byte, which points to an inlined helper with a wider return type.
// HYPOTHESIS: the helper's form; it has no address of its own.
static inline long IsYes( const char *value )
{
	if ( value && ( *value == 'y' || *value == 'Y' ) )
		return 1;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e8a6
char ParseSFCSoundTable::vfunction13( long param_1 )
{
	char *node = fn_0050e84e( param_1, 9 );
	if ( node )
		return IsYes( *(char **)( node + 0x14 ) );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e8d4
long ParseSFCSoundTable::vfunction14( long param_1 )
{
	char *node = fn_0050e84e( param_1, 12 );
	if ( node )
		return *(long *)( node + 0x14 );
	return -1;
}

// FUNCTION: STARFLEETOP 0x0050e8ee
long ParseSFCSoundTable::vfunction15( long param_1 )
{
	char *node = fn_0050e84e( param_1, 16 );
	if ( node )
		return *(long *)( node + 0x14 );
	return -1;
}

// FUNCTION: STARFLEETOP 0x0050ea3b
long ParseSFCSoundTable::vfunction20( unsigned long param_1 )
{
	if ( param_1 != 0 && param_1 <= field_002c )
	{
		for ( char *node = ( (char **)field_0024 )[param_1 - 1]; node; node = *(char **)( node + 0x8 ) )
		{
			if ( *(long *)( node + 0x10 ) == 5 )
				return *(long *)( node + 0x14 );
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050eafb
void ParseSFCSoundTable::vfunction21( void *param_1, void *param_2 )
{
	field_0034 = param_1;
	field_0038 = param_2;
}
