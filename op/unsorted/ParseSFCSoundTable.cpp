#include <new>
#include <stdlib.h>
#include <string.h>

#include "unsorted/ParseSFCSoundTable.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0050e56b
void fn_0050e56b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0050e577
ParseSFCSoundTable::ParseSFCSoundTable()
{
	vfunction3( 1, 1 );
	vfunction3( 2, 2 );
	vfunction3( 4, 1 );
	vfunction3( 3, 2 );
	vfunction3( 5, 2 );
	vfunction3( 0, 1 );
	vfunction3( 2, 1 );
	vfunction3( 9, 1 );
	vfunction3( 12, 2 );
	vfunction3( 13, 2 );
	vfunction3( 16, 2 );
	vfunction3( 17, 1 );
	vfunction3( 18, 2 );
	vfunction3( 19, 2 );
	vfunction3( 20, 2 );
	vfunction3( 20, 2 );
	field_0010 = 1;
	field_0011 = 1;
	field_001c = 0;
	field_0020 = 0;
	field_0024 = 0;
	field_0028 = 0;
	field_002c = 0;
	field_0030 = 1;
	field_0034 = 0;
	field_0038 = 0;
}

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
char ParseSFCSoundTable::vfunction1( const char *param_1 )
{
	return ParseTabData::vfunction1( param_1 );
}

// FUNCTION: STARFLEETOP 0x0050e6b2
char ParseSFCSoundTable::fn_0050e6b2( long param_1, char *param_2 )
{
	if ( stricmp( *(char **)( param_2 + 0x14 ), "wave" ) == 0 )
	{
		if ( !field_001c )
		{
			field_0020 = param_1 + 50;
			field_001c = (char *)malloc( field_0020 * sizeof( char * ) );
			memset( field_001c, 0, field_0020 * sizeof( char * ) );
		}
		else if ( param_1 >= field_0020 )
		{
			field_001c = (char *)realloc( field_001c, ( param_1 + 50 ) * sizeof( char * ) );
			memset( (char **)field_001c + field_0020, 0, ( param_1 + 50 - field_0020 ) * sizeof( char * ) );
			field_0020 = param_1 + 50;
		}
		if ( field_001c )
		{
			( (char **)field_001c )[param_1] = param_2;
			return 1;
		}
	}
	else if ( stricmp( *(char **)( param_2 + 0x14 ), "class" ) == 0 )
	{
		if ( !field_0024 )
		{
			field_0028 = param_1 + 50;
			field_0024 = (char *)malloc( field_0028 * sizeof( char * ) );
			memset( field_0024, 0, field_0028 * sizeof( char * ) );
		}
		else if ( param_1 >= field_0028 )
		{
			field_0024 = (char *)realloc( field_0024, ( param_1 + 50 ) * sizeof( char * ) );
			memset( (char **)field_0024 + field_0028, 0, ( param_1 + 50 - field_0028 ) * sizeof( char * ) );
			field_0028 = param_1 + 50;
		}
		if ( field_0024 )
		{
			( (char **)field_0024 )[param_1] = param_2;
			return 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e7f1
char ParseSFCSoundTable::vfunction2( const char *param_1 )
{
	if ( ParseTabData::vfunction2( param_1 ) )
	{
		for ( char *row = field_0004; row; row = *(char **)( row + 0x4 ) )
		{
			char *node = row;
			if ( stricmp( *(char **)( row + 0x14 ), "wave" ) == 0 )
			{
				while ( node )
				{
					if ( *(long *)( node + 0x10 ) == 13 )
					{
						fn_0050e6b2( *(long *)( node + 0x14 ), row );
						node = 0;
					}
					else
						node = *(char **)( node + 0x8 );
				}
			}
		}
		return 1;
	}
	return 0;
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

// FUNCTION: STARFLEETOP 0x0050e908
char ParseSFCSoundTable::vfunction16( long param_1, unsigned long *param_2, unsigned long *param_3 )
{
	char *first = fn_0050e84e( param_1, 18 );
	char *second = fn_0050e84e( param_1, 19 );
	if ( first && second )
	{
		*param_2 = *(unsigned long *)( first + 0x14 );
		*param_3 = *(unsigned long *)( second + 0x14 );
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e94b
char ParseSFCSoundTable::vfunction17( long param_1, unsigned long *param_2, unsigned long *param_3 )
{
	char *first = fn_0050e84e( param_1, 20 );
	char *second = fn_0050e84e( param_1, 21 );
	if ( first && second )
	{
		*param_2 = *(unsigned long *)( first + 0x14 );
		*param_3 = *(unsigned long *)( second + 0x14 );
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e98e
long ParseSFCSoundTable::vfunction18( long param_1 )
{
	char *found = fn_0050e84e( param_1, 17 );
	if ( found )
	{
		for ( unsigned long i = 0; i < field_002c; i++ )
		{
			char *node = *(char **)( ( (char **)field_0024 )[i] + 0x8 );
			if ( node && stricmp( *(char **)( found + 0x14 ), *(char **)( node + 0x14 ) ) == 0 )
				return i + 1;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e9dc
unsigned long ParseSFCSoundTable::vfunction19( long param_1, char *param_2 )
{
	if ( param_1 != 0 && (unsigned long)param_1 <= field_002c )
	{
		for ( char *node = ( (char **)field_0024 )[param_1 - 1]; node; node = *(char **)( node + 0x8 ) )
		{
			if ( *(long *)( node + 0x10 ) == 3 )
			{
				*param_2 = 1;
				char *found = node;
				for ( ; node; node = *(char **)( node + 0x8 ) )
				{
					if ( *(long *)( node + 0x10 ) == 4 )
					{
						*param_2 = stricmp( *(char **)( node + 0x14 ), "never" ) != 0;
						break;
					}
				}
				return *(unsigned long *)( found + 0x14 );
			}
		}
	}
	return 0;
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

// FUNCTION: STARFLEETOP 0x0050ea68
char *ParseSFCSoundTable::vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 )
{
	if ( param_4 == 0 )
	{
		*param_2 = 0;
		if ( stricmp( param_1, "wave" ) && stricmp( param_1, "class" ) )
		{
			field_0030 = 1;
			return 0;
		}
		field_0030 = 0;
	}
	else if ( field_0030 )
		return 0;
	char *row = ParseTabData::vfunction10( param_1, param_2, param_3, param_4, param_5 );
	if ( row && param_4 == 0 && stricmp( param_1, "class" ) == 0 )
	{
		fn_0050e6b2( field_002c, row );
		field_002c++;
	}
	return row;
}

// FUNCTION: STARFLEETOP 0x0050eafb
void ParseSFCSoundTable::vfunction21( void *param_1, void *param_2 )
{
	field_0034 = param_1;
	field_0038 = param_2;
}
