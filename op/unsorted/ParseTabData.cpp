// MATCH-ONLY: <new> declares operator delete as throw(), so the destructor has no exception frame.
#include <new>
#include <stdio.h>
#include <stdlib.h>

#include "unsorted/ParseSFCSoundTable.h"
#include "unsorted/tEntity.h"
#include "unsorted/fn_0050e501_owner.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0050df04
void fn_0050df04()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0050df10
ParseTabData::ParseTabData()
{
	field_0008 = 0;
	field_000c = 0;
	field_0010 = 0;
	field_0011 = 0;
	field_0012 = 0;
	fn_0050e456( 100 );
	field_0018 = 0;
	field_0014 = 0;
}

// FUNCTION: STARFLEETOP 0x0050df5c
void ParseTabData::vfunction4( char param_1 )
{
	field_0010 = param_1;
}

// FUNCTION: STARFLEETOP 0x0050df66
void ParseTabData::vfunction5( char param_1 )
{
	field_0011 = param_1;
}

// FUNCTION: STARFLEETOP 0x0050df70
void ParseTabData::vfunction6( char param_1 )
{
	field_0012 = param_1;
}

// HYPOTHESIS: the pointer at +0x14 is what slot 8 answers; its two types are not reconciled.
// FUNCTION: STARFLEETOP 0x0050df7a
tObject_004b14db_slot8 *tEntity::vfunction8()
{
	return (tObject_004b14db_slot8 *)fField14;
}

// FUNCTION: STARFLEETOP 0x0050df7e
ParseTabData::~ParseTabData()
{
	if( field_0008 )
		delete field_0008;
	field_0008 = 0;
}

// FUNCTION: STARFLEETOP 0x0050dfa3
char ParseTabData::vfunction1( const char *param_1 )
{
	char result = 0;
	char *text = 0;
	long size = 0;
	FILE *file = fopen( param_1, "rb" );
	if( file )
	{
		fseek( file, 0, SEEK_END );
		size = ftell( file );
		fseek( file, 0, SEEK_SET );
		text = (char *)malloc( size + 1 );
		if( text )
		{
			text[size] = 0;
			if( fread( text, 1, size, file ) == size )
				result = vfunction2( text );
			delete text;
		}
		fclose( file );
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0050e02d
char *ParseTabData::vfunction10( const char *param_1, char *param_2, long param_3, long param_4, long param_5 )
{
	if( field_0012 )
	{
		while( *param_1 <= ' ' && param_1 < param_2 )
			param_1++;
		char *last = param_2 - 1;
		while( *last <= ' ' && param_2 > param_1 )
			last--;
		param_2 = last + 1;
	}
	*param_2 = 0;

	RowColNode *node;
	if( field_0008[param_4] == 2 )
	{
		long value = atoi( param_1 );
		node = new IntNode( param_3, param_4, value );
	}
	else
		node = new StringNode( param_3, param_4, param_1 );
	if( !node )
		return (char *)node;

	// HYPOTHESIS: the chains fn_0050e501_owner holds are this table's nodes: its object here is
	// field_0004, and the owner it is passed is the node the new one is linked to.
	RowColNode *hint = (RowColNode *)param_5;
	if( hint && hint->field_000c == param_3 && !hint->field_0008 )
		( (fn_0050e501_owner *)&field_0004 )->fn_0050e524( (fn_0050e501_owner *)hint, (fn_0050e501_node *)node, true );
	else
	{
		RowColNode *at = (RowColNode *)field_0004;
		if( !at )
			field_0004 = (char *)node;
		else
		{
			bool below;
			bool done;
			do
			{
				done = true;
				if( at->field_000c == param_3 )
				{
					below = true;
					while( at->field_0008 && ( (RowColNode *)at->field_0008 )->field_0010 <= param_4 )
						at = (RowColNode *)at->field_0008;
				}
				else if( !at->field_0004 || ( (RowColNode *)at->field_0004 )->field_000c > param_3 )
					below = false;
				else
				{
					at = (RowColNode *)at->field_0004;
					done = false;
				}
			} while( !done );
			( (fn_0050e501_owner *)&field_0004 )->fn_0050e524( (fn_0050e501_owner *)at, (fn_0050e501_node *)node, below );
		}
	}
	if( param_3 >= field_0014 )
		field_0014 = param_3 + 1;
	return (char *)node;
}
