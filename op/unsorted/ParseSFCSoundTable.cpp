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
