// Unit:      unsorted/fn_00433B83.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include <string.h>
#include "Common/Thread/Optex.h"
#include "unsorted/tNetControl.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/c_004bdd0d_Object.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_004309ad_Object.h"

extern int g_008f5b38;
extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern char g_008f5b88;
extern bool g_008f5b89;	// HYPOTHESIS: set when a player's node changes; fn_00432470 clears it
extern fn_0060f640_str g_008f5b2c;
extern tOptex g_008fe8d8;
// HYPOTHESIS: 0x0c apart, as g_008f5b2c, so taken to be the same string class.
extern fn_0060f640_str g_008f5b08;
extern fn_0060f640_str g_008f5b20;
extern bool g_008f5b91;

#include "Tiger/tstring.h"
// HYPOTHESIS: the owner is unknown; the shape is the only evidence.
class fn_00433b83_owner
{
public:
	char m_00[0xc];
	tString m_0c;

	void fn_00433b83();
};

// FUNCTION: STARFLEETOP 0x00433b83
void fn_00433b83_owner::fn_00433b83()
{
	m_0c.tString::~tString();
}

// FUNCTION: STARFLEETOP 0x00433b8b
void tNetControl::fn_00433b8b( int aPlayer, tString aLine, bool aNoName, int aValue, tString *aText )
{
	c_0043127f_node *player = fn_004314f5( aPlayer );
	if( !player )
	{
		fn_0043127f();
		player = fn_004314f5( aPlayer );
		if( !player )
			return;
	}

	if( player->field_94 )
	{
		if( !aNoName )
		{
			*aText = player->field_4;
			*aText += " : ";
		}
		*aText += aLine;
		*aText += (iBasicStringElement)'\n';
		g_004bdd0d_Object.fn_004bde26( aText, aValue );
		g_008fe8d8.Enter();
		g_008f5b89 = true;
		g_008fe8d8.Leave();
	}
}

// FUNCTION: STARFLEETOP 0x00433c46
void tNetControl::fn_00433c46()
{
	if( g_008f5b3c )
	{
		field_8D00->fn_vtbl_90();
		field_8D00->fn_vtbl_0C();
		g_008f5b3c = 0;
		g_008f5b80 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x00433c7e
void tNetControl::fn_00433c7e( int a, short b )
{
	field_8D00->fn_vtbl_2C( 0x20000000, &g_008f5b2c, b, a, 10 );
}

// The class is in unsorted/c_00432e26.h; empty lines keep the line numbers.
#include "unsorted/c_00432e26.h"















// HYPOTHESIS: a node of the list at field_8CC0: the next node, a name and the
// member whose address fn_00433ca0 passes to slot 0x30 of field_8D00.
struct fn_00433ca0_node
{
	fn_00433ca0_node *next;
	char field_4[ 0xcc - 0x4 ];
	int field_CC;
};

// FUNCTION: STARFLEETOP 0x00433ca0
bool tNetControl::fn_00433ca0( fn_004309ad_Object *aSettings, const char *aName )
{
	c_00432e26 record;
	int result;	// HYPOTHESIS: a local of its own, not set when no node has the name
	if( !aName )
	{
		result = field_8D00->fn_vtbl_30( g_008f5b38, &record );
	}
	else
	{
		for( fn_00433ca0_node *node = (fn_00433ca0_node *)field_8CC0; node; node = node->next )
		{
			if( !strcmp( node->field_4, aName ) )
			{
				result = field_8D00->fn_vtbl_30( (int)&node->field_CC, &record );
				break;
			}
		}
	}
	int size = record.field_17C;
	if( size >= 10 )
	{
		memcpy( aSettings, record.field_28, 10 );
		if( !result )
			return true;
		else
			return false;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00433d8a
void tNetControl::fn_00433d8a()
{
	if( fn_004317c3() )
	{
		fn_004309ad_Object settings;
		fn_00433ca0( &settings, 0 );
		char *session = fn_00432cea();
		field_8D00->fn_vtbl_2C( 0x1000, &g_008f5b2c, *(short *)( session + 0xdc ), (int)&settings, 10 );
	}
}

// FUNCTION: STARFLEETOP 0x00433dde
bool tNetControl::fn_00433dde()
{
	c_00432e26 record;
	bool result = false;
	field_8D00->fn_vtbl_30( g_008f5b38, &record );
	if( record.field_20 == 0x1000 )
		result = true;
	return result;
}

// FUNCTION: STARFLEETOP 0x00433e51
bool tNetControl::fn_00433e51()
{
	fn_00431917();
	bool flag;
	if( !field_8D00->fn_vtbl_58( &g_008f5b20, &g_008f5b2c, &g_008f5b08, &flag, 6 ) )
	{
		g_008f5b3c = 5;
		if( flag )
			g_008f5b80 |= 8;
		else
			g_008f5b80 |= 0x10;
		g_008f5b80 |= 4;
		g_008f5b91 = true;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00433eb7
bool tNetControl::fn_00433eb7()
{
	char flag = g_008f5b80 & 8;
	int error;
	if( flag )
		error = field_8D00->fn_vtbl_60( 1 );
	else
		error = field_8D00->fn_vtbl_60( 0 );
	if( error )
		return false;
	g_008f5b84 = field_8D00->fn_vtbl_3C();
	gObject_0092deb4->vfunction59( g_008f5b84 );
	field_8D00->fn_vtbl_20( 0x20000000, &g_008f5b38 );
	g_008f5b88 = 1;
	fn_00431200();
	g_008f5b80 = 4;
	if( flag )
		g_008f5b80 = 0xc;
	return true;
}

// FUNCTION: STARFLEETOP 0x00433f3e
void tNetControl::fn_00433f3e()
{
	field_8D00->fn_vtbl_70();
}

// FUNCTION: STARFLEETOP 0x00433f49
void tNetControl::fn_00433f49( unsigned int n )
{
	if( n > field_8CD4 )
		field_8CD4 = n;
}

// FUNCTION: STARFLEETOP 0x00433f5c
int tNetControl::fn_00433f5c( const char *a )
{
	fn_0060f640_str first( "" );
	fn_0060f640_str second( a );
	return field_8D00->fn_vtbl_44( &second, &first );
}

// FUNCTION: STARFLEETOP 0x00433fca
void tNetControl::fn_00433fca( int a )
{
	field_8D00->fn_vtbl_48( a );
}

// FUNCTION: STARFLEETOP 0x00433fdc
void tNetControl::fn_00433fdc( int a, const char *b )
{
	{
		fn_0060f640_str name( b );
		field_8D00->fn_vtbl_4C( a, &name );
	}
	g_008fe8d8.Enter();
	g_008f5b89 = true;
	g_008fe8d8.Leave();
}
