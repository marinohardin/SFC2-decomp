#include <stdlib.h>
#include <string.h>
#include "Tiger/tbasic.h"
#include "unsorted/ParseSFCSoundTable.h"

// Splits the text into cells: a tab ends a cell, a line end or the end of the text ends a row.
// FUNCTION: STARFLEETOP 0x0050e21d
char ParseTabData::vfunction2( const char *param_1 )
{
	const char *p = param_1;
	long row = 0;
	long column = 0;
	const char *start = p;
	long last = 0;
	char c;
	while( ( c = *p ) != 0 )
	{
		bool cellEnd = c == '\t' || c == '\n' || ( c == '\r' && p[1] == '\n' ) || p[1] == 0;
		bool store = true;
		if( cellEnd )
		{
			if( field_0011 && !field_0008[column] )
				store = false;
			if( field_0010 && column == 0 && start == p )
			{
				while( c )
				{
					if( c == '\n' )
					{
						p++;
						start = p;
						break;
					}
					c = *++p;
				}
				row++;
				continue;
			}
		}
		if( c == '\t' )
		{
			if( store && start != p )
				last = (long)vfunction10( start, (char *)p, row, column, last );
			column++;
			start = p + 1;
		}
		else if( c == '\n' || ( c == '\r' && p[1] == '\n' ) || p[1] == 0 )
		{
			bool carriageReturn = c == '\r';
			if( store && start != p )
				last = (long)vfunction10( start, (char *)p, row, column, last );
			row++;
			column = 0;
			start = p + 1;
			if( carriageReturn )
			{
				start++;
				p++;
			}
		}
		p++;
	}
	return 1;
}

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

// FUNCTION: STARFLEETOP 0x0050e379
ParseTabData::RowColNode *ParseTabData::fn_0050e379( unsigned long param_1, unsigned long param_2 )
{
	RowColNode *node = 0;
	if( field_0018 && ( (RowColNode *)field_0018 )->field_000c <= param_1 )
		node = (RowColNode *)field_0018;
	if( !node )
		node = (RowColNode *)field_0004;
	for( ; node; node = (RowColNode *)node->field_0004 )
	{
		if( node->field_000c == param_1 )
		{
			field_0018 = (char *)node;
			do
			{
				if( node->field_0010 == param_2 )
					return node;
				if( node->field_0010 > param_2 )
					break;
				node = (RowColNode *)node->field_0008;
			}
			while( node );
			break;
		}
		if( node->field_000c > param_1 )
			break;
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

// HYPOTHESIS: 71.86%; only the two returns differ. The original shares one epilogue between
// them, the rebuilt one writes it out twice.
// FUNCTION: STARFLEETOP 0x0050e456
char ParseTabData::fn_0050e456( unsigned long param_1 )
{
	if( param_1 > field_000c )
	{
		long *kinds = (long *)malloc( param_1 * sizeof( long ) );
		if( kinds )
		{
			memset( kinds, 0, param_1 * sizeof( long ) );
			if( field_0008 )
			{
				memcpy( kinds, field_0008, field_000c * sizeof( long ) );
				delete field_0008;
			}
			field_0008 = kinds;
			field_000c = param_1;
		}
		else
			return 0;
	}
	return 1;
}
