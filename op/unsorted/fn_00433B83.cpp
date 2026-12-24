// Unit:      unsorted/fn_00433B83.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tNetControl.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_004309ad_Object.h"

extern int g_008f5b38;
extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern fn_0060f640_str g_008f5b2c;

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
void tNetControl::fn_00433c7e( int a, int b )
{
	field_8D00->fn_vtbl_2C( 0x20000000, &g_008f5b2c, b, a, 10 );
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

// HYPOTHESIS: the 0x180-byte record 0x00432e26 builds and slot 0x30 of field_8D00 fills; its
// name is not known. field_20 is compared with the 0x1000 that fn_00433d8a sends.
class c_00432e26
{
public:
	c_00432e26();
	virtual ~c_00432e26() {}

	fn_0060f640_str field_4;
	char pad10[ 0x20 - 0x10 ];
	int field_20;
	char pad24[ 0x180 - 0x24 ];
};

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

// FUNCTION: STARFLEETOP 0x00433f49
void tNetControl::fn_00433f49( unsigned int n )
{
	if( n > field_8CD4 )
		field_8CD4 = n;
}

// FUNCTION: STARFLEETOP 0x00433fca
void tNetControl::fn_00433fca( int a )
{
	field_8D00->fn_vtbl_48( a );
}
