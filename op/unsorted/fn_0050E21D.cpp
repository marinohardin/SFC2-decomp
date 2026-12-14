#include "Tiger/tbasic.h"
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

// FUNCTION: STARFLEETOP 0x0050e3be
char ParseTabData::vfunction8( unsigned long param_1, unsigned long param_2, char **param_3 )
{
	assert( param_2 >= field_000c || field_0008[param_2] <= 1 );
	*param_3 = 0;
	StringNode *node = (StringNode *)fn_0050e379( param_1, param_2 );
	if( node )
	{
		*param_3 = node->field_0014;
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050e40a
char ParseTabData::vfunction7( unsigned long param_1, unsigned long param_2, long *param_3 )
{
	assert( param_2 < field_000c && field_0008[param_2] == 2 );
	*param_3 = 0;
	IntNode *node = (IntNode *)fn_0050e379( param_1, param_2 );
	if( node )
	{
		*param_3 = node->field_0014;
		return 1;
	}
	return 0;
}
