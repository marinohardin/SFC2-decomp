#include "unsorted/ParseSFCSoundTable.h"

// FUNCTION: STARFLEETOP 0x0050e340
char ParseTabData::vfunction3( unsigned short param_1, long param_2 )
{
	if( param_1 >= field_000c && !fn_0050e456( param_1 + 100 ) )
		return 0;
	if( field_0008 && param_1 < field_000c )
	{
		field_0008[param_1] = param_2;
		return 1;
	}
	return 0;
}
