// Unit:      unsorted/tMetaMapControl.cpp
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tMetaMapControl.h"
#include "unsorted/tCompassRose.h"
#include "unsorted/tApplication.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tVisGroup.h"

// 0x005e0d50 is tMetaMapNormalIcon's implicit destructor, which 0x005e45d3 below calls and the
// compiler emits in this unit: a claim by symbol, with no body (harness/SRC_LAYOUT.md).
// FUNCTION: STARFLEETOP 0x005e0d50 ??1tMetaMapNormalIcon@@QAE@XZ
//

// FUNCTION: STARFLEETOP 0x005e2f95
tMetaMapControl::tMetaMapControl()
	: field_17c( 0 ), field_1c4( 1 )
{
	tObjBase::vfunction1( 1 );
	field_180 = new tCompassRose( this );
	field_1d4 = 0;
	field_1d8 = 0;
	field_1e4 = 0;
	field_1e8 = false;
}

// FUNCTION: STARFLEETOP 0x005e3090
// FUNCTION: STARFLEETOP 0x005e30ac
tMetaMapControl::~tMetaMapControl()
{
	fn_005e36a3();
	delete field_180;
	field_180 = 0;
}

// The map panel the callers below reach is declared in unsorted/tMetaClientMapPanel.h;
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

#include "unsorted/fn_004cf594_class.h"
// The declaration that stood here is in fn_004cf594_class.h, shared with the unit that
// defines its function; the blank lines keep this unit's line numbers.









#include "unsorted/fn_0060a54d_class.h"
// The class and fn_00607d61 are declared there; empty lines keep the line numbers.










// HYPOTHESIS: makes the drawing colour from red, green and blue (0x005e374b passes the bytes of
// a 0x00rrggbb value unmasked).
int fn_00607906( int red, int green, int blue );

// FUNCTION: STARFLEETOP 0x005e3148
void tMetaMapControl::fn_005e3148( int param_1 )
{
	field_1c4 = param_1;
	fn_00607d61()->dc_GetMapPanel()->fn_005e5e24( param_1 );
	fn_005e3b86();
	field_180->fn_005e2501();
	if ( g_p008cc580->vfunction5( "Meta", "EmpireMapView", 0 ) == 1 )
		fn_005e326c( false );
	else
		fn_005e326c( true );
	fn_0045f4c2();
	if ( field_17c != 0 )
	{
		field_17c->fn_005eadc8();
	}
}

// FUNCTION: STARFLEETOP 0x005e31be
void tMetaMapControl::fn_005e31be()
{
	field_180->fn_005e2539();
	if ( field_17c != 0 )
	{
		field_17c->fn_005eadcd();
	}
}

// FUNCTION: STARFLEETOP 0x005e31dd
void tMetaMapControl::fn_005e31dd( int param_1 )
{
	int state = field_1c4;
	if ( state == 2 )
	{
		if ( param_1 == 1 )
		{
			field_1c4 = 1;
			if ( field_17c != 0 )
			{
				field_17c->fn_005eae34();
			}
		}
	}
	else if ( state == 1 )
	{
		if ( param_1 == -1 )
		{
			field_1c4 = 2;
			if ( field_17c != 0 )
			{
				field_17c->fn_005eae4a();
			}
		}
		if ( param_1 == 1 )
		{
			field_1c4 = 0;
		}
	}
	else if ( state == 0 )
	{
		if ( param_1 == -1 )
		{
			field_1c4 = 1;
		}
	}
	fn_00607d61()->dc_GetMapPanel()->fn_005e5e24( field_1c4 );
}

// FUNCTION: STARFLEETOP 0x005e326c
void tMetaMapControl::fn_005e326c( int param_1 )
{
	field_1c8 = param_1;
	fn_004cf594_class *view = fn_00607d61()->fn_005e488e();
	if ( field_1c8 == 0 )
	{
		g_p008cc580->vfunction6( "Meta", "EmpireMapView", 1 );
		view->fn_004cf594( 0 );
	}
	else
	{
		g_p008cc580->vfunction6( "Meta", "EmpireMapView", 0 );
		view->fn_004cf594( 1 );
	}
	view->fn_004c2288();
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e32d7
void tMetaMapControl::fn_005e32d7( int param_1 )
{
	std::vector<tMetaMapNormalHex> list1;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6aeb( param_1, list1 );
	std::vector<tMetaMapNormalHex>::iterator it1;
	for ( it1 = list1.begin(); it1 != list1.end(); it1++ )
	{
		fn_005e381f( it1, param_1 );
	}

	std::vector<tMetaMapNormalIcon> list2;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6dea( param_1, list2 );
	std::vector<tMetaMapNormalIcon>::iterator it2;
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( !( it2->field_4c & 0x1 ) )
			fn_005e36cd( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( it2->field_4c & 0x1 )
			fn_005e36cd( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( ( it2->field_4c & 0x80 ) || ( it2->field_4c & 0x300 ) )
			fn_005e37c4( it2, param_1, it2->field_50 );
	}
}

// FUNCTION: STARFLEETOP 0x005e33f4
void tMetaMapControl::fn_005e33f4( int param_1 )
{
	std::vector<tMetaMapNormalHex> list1;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6aeb( param_1, list1 );
	std::vector<tMetaMapNormalHex>::iterator it1;
	for ( it1 = list1.begin(); it1 != list1.end(); it1++ )
	{
		fn_005e3891( it1, param_1 );
	}

	std::vector<tMetaMapNormalIcon> list2;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6dea( param_1, list2 );
	std::vector<tMetaMapNormalIcon>::iterator it2;
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( !( it2->field_4c & 0x1 ) )
			fn_005e36cd( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( it2->field_4c & 0x1 )
			fn_005e36cd( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( ( it2->field_4c & 0x80 ) || ( it2->field_4c & 0x300 ) )
			fn_005e37d8( it2, param_1, it2->field_50 );
	}
}

// FUNCTION: STARFLEETOP 0x005e3511
void tMetaMapControl::fn_005e3511( int param_1 )
{
	std::vector<tMetaMapNormalHex> list1;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6aeb( param_1, list1 );
	std::vector<tMetaMapNormalHex>::iterator it1;
	for ( it1 = list1.begin(); it1 != list1.end(); it1++ )
	{
		fn_005e3903( it1, param_1 );
	}

	std::vector<tMetaMapNormalIcon> list2;
	fn_00607d61()->dc_GetMapPanel()->fn_005e6dea( param_1, list2 );
	std::vector<tMetaMapNormalIcon>::iterator it2;
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( !( it2->field_4c & 0x1 ) )
			fn_005e370c( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( it2->field_4c & 0x1 )
			fn_005e36cd( it2, param_1 );
	}
	for ( it2 = list2.begin(); it2 != list2.end(); it2++ )
	{
		if ( it2->field_14 == 5 )
			fn_005e37d8( it2, param_1, it2->field_50 );
	}
}

// FUNCTION: STARFLEETOP 0x005e361d
void tMetaMapControl::fn_005e361d( const tRect *area )
{
	if ( field_17c != 0 )
	{
		fn_00607d61()->dc_GetMapPanel()->fn_005e7539( area, field_17c );
		if ( field_1c4 != 2 )
		{
			c_tScrollBar_FieldA8 *image = field_17c->fn_005eaddc();
			tPoint point = field_17c->fn_005eae6e();
			if ( image != 0 )
			{
				field_14->fn_00675280( image, point.x, point.y, area, 0, 1 );
			}
		}
		if ( !field_17c->fn_005eae11() )
		{
			fn_005e36a3();
		}
	}
}

// FUNCTION: STARFLEETOP 0x005e36a3
void tMetaMapControl::fn_005e36a3()
{
	if ( field_17c != 0 )
	{
		delete field_17c;
		field_17c = 0;
		fn_0045f4c2();
		field_1e8 = true;
	}
}

// FUNCTION: STARFLEETOP 0x005e36cd
void tMetaMapControl::fn_005e36cd( tMetaMapNormalIcon *entry, int param_2 )
{
	if ( fn_005e30ac_images( field_1a4 ).size() != 0 )
	{
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_1a4 )[ entry->field_14 ], -1, -1, -1 );
	}
}

// FUNCTION: STARFLEETOP 0x005e370c
void tMetaMapControl::fn_005e370c( tMetaMapNormalIcon *entry, int param_2 )
{
	if ( fn_005e30ac_images( field_1b4 ).size() != 0 )
	{
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_1b4 )[ entry->field_14 ], -1, -1, -1 );
	}
}

// FUNCTION: STARFLEETOP 0x005e374b
void tMetaMapControl::fn_005e374b( tMetaMapSprite *entry, int param_2, c_tScrollBar_FieldA8 *image, int x, int y, unsigned long color )
{
	if ( image != 0 )
	{
		if ( x == -1 && y == -1 )
		{
			x = entry->field_2c;
			y = entry->field_2e;
		}
		if ( color == 0xffffffff )
		{
			color = fn_005e3935( entry );
		}
		fn_005e3a37( entry, &color );
		// HYPOTHESIS: param_2 (the value 0x005e32d7 and its siblings pass down) is the draw area.
		field_14->fn_00675280( image, x, y, (const tRect *)param_2, fn_00607906( color >> 16, color >> 8, color ), 1 );
	}
}

// FUNCTION: STARFLEETOP 0x005e37c4
void tMetaMapControl::fn_005e37c4( tMetaMapNormalIcon *entry, int param_2, int param_3 )
{
	fn_005e37d8( entry, param_2, param_3 );
}

// FUNCTION: STARFLEETOP 0x005e37d8
void tMetaMapControl::fn_005e37d8( tMetaMapNormalIcon *entry, int param_2, int param_3 )
{
	if ( fn_005e30ac_images( field_1a4 ).size() != 0 )
	{
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_1a4 )[ entry->field_14 ], entry->field_2c, entry->field_2e, param_3 );
	}
}

// FUNCTION: STARFLEETOP 0x005e381f
void tMetaMapControl::fn_005e381f( tMetaMapNormalHex *entry, int param_2 )
{
	if ( fn_005e30ac_images( field_184 ).size() != 0 )
	{
		const tPoint &point = entry->fn_005e488e();
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_184 )[ 24 ], point.x, point.y, -1 );
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_184 )[ entry->field_14 ], entry->field_2c, entry->field_2e, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x005e3891
void tMetaMapControl::fn_005e3891( tMetaMapNormalHex *entry, int param_2 )
{
	if ( fn_005e30ac_images( field_194 ).size() != 0 )
	{
		const tPoint &point = entry->fn_005e488e();
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_194 )[ 24 ], point.x, point.y, -1 );
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_194 )[ entry->field_14 ], entry->field_2c, entry->field_2e, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x005e3903
void tMetaMapControl::fn_005e3903( tMetaMapNormalHex *entry, int param_2 )
{
	if ( fn_005e30ac_images( field_1b4 ).size() != 0 )
	{
		fn_005e374b( entry, param_2, fn_005e30ac_images( field_1b4 )[ 0 ], -1, -1, -1 );
	}
}

// HYPOTHESIS: a table of colours 0x005e3935 indexes when the entry's +0x40 flag is clear.
extern unsigned long g_00c39058[];

// FUNCTION: STARFLEETOP 0x005e3935
unsigned long tMetaMapControl::fn_005e3935( tMetaMapSprite *entry )
{
	int index = entry->vfunction0( field_1c8 );
	unsigned long color;
	if ( entry->field_40 )
		color = fn_005e397b( fn_005e396d( index ) );
	else
		color = g_00c39058[ index ];
	return color;
}

// HYPOTHESIS: a table of three-byte colours (red, green, blue) 0x005e396d indexes.
extern unsigned char g_007b5038[][ 3 ];

// FUNCTION: STARFLEETOP 0x005e396d
unsigned char *tMetaMapControl::fn_005e396d( int param_1 )
{
	return g_007b5038[ param_1 ];
}

// HYPOTHESIS: a brightness scale 0x005e397b applies to each colour channel.
extern float g_007b5098;

// FUNCTION: STARFLEETOP 0x005e397b
unsigned long tMetaMapControl::fn_005e397b( unsigned char *param_1 )
{
	unsigned long r = param_1[ 0 ];
	unsigned long g = param_1[ 1 ];
	unsigned long b = param_1[ 2 ];
	if ( r > 230 || g > 230 || b > 230 )
	{
		r += 64;
		g += 64;
		b += 64;
	}
	if ( r < 5 && g < 5 && b < 5 )
	{
		r = g = b = 128;
	}
	unsigned long red = (unsigned long)( r * g_007b5098 );
	unsigned long rr = red > 255 ? 255 : red;
	unsigned long green = (unsigned long)( g * g_007b5098 );
	unsigned long gg = green > 255 ? 255 : green;
	unsigned long blue = (unsigned long)( b * g_007b5098 );
	unsigned long bb = blue > 255 ? 255 : blue;
	return (unsigned char)rr | ( (unsigned short)(unsigned char)gg << 8 ) | ( (unsigned long)(unsigned char)bb << 16 );
}

// HYPOTHESIS: the scale 0x005e3a37 applies to each channel when the entry's +0x44 is 2.
extern float g_007b509c;

// FUNCTION: STARFLEETOP 0x005e3a37
void tMetaMapControl::fn_005e3a37( tMetaMapSprite *entry, unsigned long *color )
{
	if ( color )
	{
		if ( *color == 0 )
			*color = 0xffffff;
		unsigned long c = *color;
		unsigned long b = ( c >> 16 ) & 0xff;
		unsigned long g = ( c >> 8 ) & 0xff;
		unsigned long r = c & 0xff;
		if ( entry->field_44 == 2 )
		{
			b = (unsigned long)( b * g_007b509c );
			g = (unsigned long)( g * g_007b509c );
			r = (unsigned long)( r * g_007b509c );
		}
		*color = (unsigned char)b | ( (unsigned short)(unsigned char)g << 8 ) | ( (unsigned long)(unsigned char)r << 16 );
	}
}
template<> std::vector< tString >::iterator std::vector< tString >::erase( iterator _F, iterator _L ); template<> void std::vector< tString >::insert( iterator _P, size_type _M, const tString& _X );
// FUNCTION: STARFLEETOP 0x005e3ad8
void tMetaMapControl::fn_005e3ad8()
{
	std::vector<tString> *list = fn_00607d61()->fn_0055e60f();
	list->clear();
	list->push_back( "Empires View" );
	list->push_back( "Cartels View" );
	fn_005e4455();
}

// FUNCTION: STARFLEETOP 0x005e3b6e
void tMetaMapControl::fn_005e3b6e()
{
	fn_00607d61()->dc_ClearDropLists();
	fn_005e4455();
}

// FUNCTION: STARFLEETOP 0x005e3b86
void tMetaMapControl::fn_005e3b86()
{
	fn_005e3ba5();
	fn_005e3d73();
	fn_005e3e48();
	fn_005e3f1d();
}

// Defined in unsorted/fn_005E2501.cpp.
extern std::string g_00c39048;
extern std::string g_00c39038;
extern std::string g_00c39028;
extern std::string g_00c39018;
extern std::string g_00c39008;
extern std::string g_00c38ff8;
extern std::string g_00c38fe8;
extern std::string g_00c38fd8;
extern std::string g_00c38fc8;
extern std::string g_00c38fb8;

// FUNCTION: STARFLEETOP 0x005e3ba5
void tMetaMapControl::fn_005e3ba5()
{
	fn_005e30ac_images( field_1a4 ).assign( 0x18, 0 );
	fn_005e30ac_images( field_1a4 )[ 1 ] = fn_005e3f82( g_00c39038, 0 );
	fn_005e30ac_images( field_1a4 )[ 2 ] = fn_005e3f82( g_00c39028, 0 );
	fn_005e30ac_images( field_1a4 )[ 0 ] = fn_005e3f82( g_00c39018, 0 );
	fn_005e30ac_images( field_1a4 )[ 6 ] = fn_005e3f82( g_00c39048, 0 );
	fn_005e30ac_images( field_1a4 )[ 7 ] = fn_005e3f82( g_00c39048, 1 );
	fn_005e30ac_images( field_1a4 )[ 8 ] = fn_005e3f82( g_00c39048, 2 );
	fn_005e30ac_images( field_1a4 )[ 9 ] = fn_005e3f82( g_00c39048, 3 );
	fn_005e30ac_images( field_1a4 )[ 10 ] = fn_005e3f82( g_00c39048, 4 );
	fn_005e30ac_images( field_1a4 )[ 11 ] = fn_005e3f82( g_00c39048, 5 );
	fn_005e30ac_images( field_1a4 )[ 12 ] = fn_005e3f82( g_00c39048, 6 );
	fn_005e30ac_images( field_1a4 )[ 13 ] = fn_005e3f82( g_00c39048, 7 );
	fn_005e30ac_images( field_1a4 )[ 14 ] = fn_005e3f82( g_00c39048, 8 );
	fn_005e30ac_images( field_1a4 )[ 15 ] = fn_005e3f82( g_00c39008, 0 );
	fn_005e30ac_images( field_1a4 )[ 16 ] = fn_005e3f82( g_00c38ff8, 0 );
	fn_005e30ac_images( field_1a4 )[ 17 ] = fn_005e3f82( g_00c38fe8, 0 );
	fn_005e30ac_images( field_1a4 )[ 3 ] = fn_005e3f82( g_00c38fd8, 0 );
	fn_005e30ac_images( field_1a4 )[ 4 ] = fn_005e3f82( g_00c38fc8, 0 );
	fn_005e30ac_images( field_1a4 )[ 5 ] = fn_005e3f82( g_00c38fb8, 0 );
}

extern std::string g_00c38f58;
extern std::string g_00c38f48;
extern std::string g_00c38f38;
extern std::string g_00c38f28;
extern std::string g_00c38f18;

// FUNCTION: STARFLEETOP 0x005e3d73
void tMetaMapControl::fn_005e3d73()
{
	int i;
	fn_005e30ac_images( field_184 ).assign( 0x19, 0 );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_184 )[ i ] = fn_005e3f82( g_00c38f58, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_184 )[ i + 12 ] = fn_005e3f82( g_00c38f48, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_184 )[ i + 6 ] = fn_005e3f82( g_00c38f38, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_184 )[ i + 18 ] = fn_005e3f82( g_00c38f28, i );
	fn_005e30ac_images( field_184 )[ 24 ] = fn_005e3f82( g_00c38f18, 0 );
}

extern std::string g_00c38fa8;
extern std::string g_00c38f98;
extern std::string g_00c38f88;
extern std::string g_00c38f78;
extern std::string g_00c38f68;

// FUNCTION: STARFLEETOP 0x005e3e48
void tMetaMapControl::fn_005e3e48()
{
	int i;
	fn_005e30ac_images( field_194 ).assign( 0x19, 0 );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_194 )[ i ] = fn_005e3f82( g_00c38fa8, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_194 )[ i + 12 ] = fn_005e3f82( g_00c38f98, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_194 )[ i + 6 ] = fn_005e3f82( g_00c38f88, i );
	for ( i = 0; i < 6; i++ )
		fn_005e30ac_images( field_194 )[ i + 18 ] = fn_005e3f82( g_00c38f78, i );
	fn_005e30ac_images( field_194 )[ 24 ] = fn_005e3f82( g_00c38f68, 0 );
}

extern std::string g_00c38f08;
extern std::string g_00c38ef8;
extern std::string g_00c38ee8;

// FUNCTION: STARFLEETOP 0x005e3f1d
void tMetaMapControl::fn_005e3f1d()
{
	fn_005e30ac_images( field_1b4 ).assign( 3, 0 );
	fn_005e30ac_images( field_1b4 )[ 0 ] = fn_005e3f82( g_00c38f08, 0 );
	fn_005e30ac_images( field_1b4 )[ 1 ] = fn_005e3f82( g_00c38ef8, 0 );
	fn_005e30ac_images( field_1b4 )[ 2 ] = fn_005e3f82( g_00c38ee8, 0 );
}

#include "unsorted/c_0092e4a0_Object.h"
// The class is in unsorted/c_0092e4a0_Object.h; empty lines keep the line numbers.





extern c_0092e4a0_Object g_0092e4a0;

// FUNCTION: STARFLEETOP 0x005e3f82
c_tScrollBar_FieldA8 *tMetaMapControl::fn_005e3f82( const std::string &name, int index )
{
	c_00677060_Result *found = g_00c69100.fn_00677060( g_0092e4a0.fn_004d467a( name.c_str() ) );
	assert( found );
	return g_00c69100.fn_00677380( found->field_128[ index ] );
}

// FUNCTION: STARFLEETOP 0x005e3fdd
void tMetaMapControl::vfunction8( const tRect *area )
{
	tObjBase::vfunction8( area );
	tRect clipped( field_34.left, field_34.top, field_34.right, field_34.bottom );
	clipped.mClip( area );
	field_1dc = *area;
	field_1e4 = (int)&field_1dc;	// HYPOTHESIS: +0x1e4 points at the area kept at +0x1dc.
	// HYPOTHESIS: the int the three drawing passes hand down is this clipped area (0x005e374b
	// reads it as one).
	switch ( field_1c4 )
	{
	case 0:
		fn_005e32d7( (int)&clipped );
		break;
	case 1:
		fn_005e33f4( (int)&clipped );
		break;
	case 2:
		fn_005e3511( (int)&clipped );
		break;
	}
	fn_005e361d( &clipped );
}

#include "unsorted/fn_005eb3c5_class.h"
// The class is in unsorted/fn_005eb3c5_class.h; empty lines keep the line numbers.













// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
// HYPOTHESIS: a double constant at 0x007b5170, the interval between updates.
extern const double g_007b5170;

// FUNCTION: STARFLEETOP 0x005e4089
void tMetaMapControl::vfunction30()
{
	double now = g_00c7c148;
	if ( now - field_1d4 < g_007b5170 )
		return;
	field_1d4 = now;
	if ( fn_00607d61()->dc_GetMapPanel() == 0 )
		return;
	if ( fn_00607d61()->dc_GetMapPanel()->fn_005e5a8f() )
		fn_0045f4c2();
	else if ( field_17c != 0 )
		fn_0045f4c2();
	else
	{
		if ( field_1e8 )
		{
			fn_0045f4c2();
			field_1e8 = false;
		}
		field_1e4 = 0;
	}
	fn_005eb3c5_class pair;
	if ( fn_00607d61()->dc_GetMapPanel()->fn_005e5b2d( (tMetaClientMapReceiver*) &pair ) )
	{
		fn_005e36a3();
		if ( pair.fn_005eb407() )
			field_17c = new tMovementArrow( pair );
	}
}

// HYPOTHESIS: inline, since 0x005e4089 destroys its local member by member; this out-of-line
// copy (two tHexPoint destructors under its own unwind frame) serves the unwind path.
// FUNCTION: STARFLEETOP 0x005e41b6
inline fn_005eb3c5_class::~fn_005eb3c5_class()
{
}

// FUNCTION: STARFLEETOP 0x005e41ec
void tMetaMapControl::fn_005e41ec()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e7778( 1, &field_34 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e4211
void tMetaMapControl::fn_005e4211()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e7778( 0, &field_34 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e4236
void tMetaMapControl::fn_005e4236()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e7778( 3, &field_34 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e425b
void tMetaMapControl::fn_005e425b()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e7778( 2, &field_34 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e4280
void tMetaMapControl::fn_005e4280()
{
	fn_005e31dd( 1 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e4293
void tMetaMapControl::fn_005e4293()
{
	fn_005e31dd( -1 );
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e42a6
void tMetaMapControl::fn_005e42a6()
{
	if ( fn_00607d61()->dc_GetMapPanel() != 0 )
	{
		fn_00607d61()->dc_GetMapPanel()->fn_005e5c72( fn_00607d61()->dc_GetMapPanel()->fn_005e5d7a() );
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x005e4315
void tMetaMapControl::fn_005e4315( int param_1 )
{
	switch ( param_1 )
	{
	case 0:
		fn_005e326c( false );
		break;
	case 1:
		fn_005e326c( true );
		break;
	}
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x005e433c
void tMetaMapControl::fn_005e433c()
{
	if ( field_1c8 == 0 )
		fn_005e326c( true );
	else
		fn_005e326c( false );
}

// FUNCTION: STARFLEETOP 0x005e4351
int tMetaMapControl::fn_005e4351()
{
	return field_1c8;
}

// FUNCTION: STARFLEETOP 0x005e4358
void tMetaMapControl::fn_005e4358( long *msg )
{
	// HYPOTHESIS: +0x14 of the message holds flags; bit 0 set means the key went down.
	char down = *(unsigned char *)&msg[ 5 ] & 1;
	switch ( msg[ 0 ] )
	{
	case 0x100:
		switch ( msg[ 1 ] )
		{
		case 0x54:
		case 0x74:
			if ( down )
				fn_005e433c();
			break;
		case 0x105:
			fn_005e4293();
			break;
		case 0x106:
			fn_005e4280();
			break;
		case 0x109:
			fn_005e41ec();
			break;
		case 0x10a:
			fn_005e4236();
			break;
		case 0x10b:
			fn_005e4211();
			break;
		case 0x10c:
			fn_005e425b();
			break;
		}
		break;
	case 0x10013:
		fn_005e4426( msg );
		break;
	case 0x10017:
		fn_005e4417( msg );
		break;
	}
	field_180->fn_005e254f( msg );
}

// FUNCTION: STARFLEETOP 0x005e4417
void tMetaMapControl::fn_005e4417( long *msg )
{
	fn_00607d61()->fn_005e488e();
}

// FUNCTION: STARFLEETOP 0x005e4426
void tMetaMapControl::fn_005e4426( long *msg )
{
	fn_004cf594_class *view = fn_00607d61()->fn_005e488e();
	view->fn_004cf594( msg[ 1 ] );
	fn_005e4315( view->field_18 );
}

// FUNCTION: STARFLEETOP 0x005e4455
void tMetaMapControl::fn_005e4455()
{
	fn_00607d61()->fn_005e488e()->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x005e4468
void tMetaMapControl::fn_005e4468()
{
	field_1e8 = true;
}

// FUNCTION: STARFLEETOP 0x005e4470
bool tMetaMapControl::vfunction31( c_tListBox_Base_Event *event )
{
	tMetaClientMapPanel *map = fn_00607d61()->dc_GetMapPanel();
	if ( vfunction14() || ( field_40 & 1 ) == 0 || map == 0 )
		return false;

	bool redraw = false;
	{
		tPoint point( event->field_04, event->field_08 );
		if ( event->field_00 == 1 )
		{
			map->fn_005e7f60( &point, &field_34 );
			redraw = true;
		}
		else if ( event->field_00 == 6 )
		{
			map->fn_005e800f( &point, &field_34 );
			redraw = true;
		}
		else if ( event->field_00 == 2 )
		{
			fn_005e42a6();
			redraw = true;
		}
		else
			map->fn_005e620c( (long) &point, (long) &field_34, &redraw ); // HYPOTHESIS: the panel declares the first two arguments long; the caller passes the mouse point and the control's rectangle
	}
	if ( redraw )
		fn_0045f4c2();
	return tButton::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x005e4531
void tMetaMapControl::vfunction43( int param_1 )
{
	// HYPOTHESIS: the object at +0x74 is a tMachine and this control is passed as its group.
	( (tMachine*) &field_74 )->fn_0067f090( (tVisGroup*) (tVisObject*) this, 2, 0 );
}
// MATCH-ONLY: the library's vector assign for the image pointer vectors (0x005e3ba5 and its neighbours call it), written out like the destructors below.
// FUNCTION: STARFLEETOP 0x005e4541
template<> void std::vector<c_tScrollBar_FieldA8 *>::assign( size_type _N, const value_type &_X ) { if ( size() < _N ) insert( end(), _N - size(), _X ); else if ( _N < size() ) erase( begin() + _N, end() ); }
// MATCH-ONLY: the library's vector destructor for the records 0x005e6aeb fills (destroyed second by 0x005e32d7 and its neighbours); the original is the template in the library header. It is written out here, line for line, so that it has source lines in this unit.
// FUNCTION: STARFLEETOP 0x005e45a0
template<>
std::vector<tMetaMapNormalHex>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: the library's vector destructor for the records 0x005e6dea fills (destroyed
// first), written out like the one above.
// FUNCTION: STARFLEETOP 0x005e45d3
template<>
std::vector<tMetaMapNormalIcon>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: the library's vector erase for the image pointer vectors, which assign() calls;
// written out like the destructors above.
// FUNCTION: STARFLEETOP 0x005e4606
template<>
std::vector<c_tScrollBar_FieldA8 *>::iterator std::vector<c_tScrollBar_FieldA8 *>::erase( iterator _F, iterator _L )
{
	iterator _S = copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return ( _F );
}

// 0x005e4638, next in address order, is tMetaMapNormalHex's implicit destructor, which the
// compiler emits in this unit: a claim by symbol, with no body (harness/SRC_LAYOUT.md).
// FUNCTION: STARFLEETOP 0x005e4638 ??1tMetaMapNormalHex@@QAE@XZ
//

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e4692
void fn_005e4692()
{
	atexit( fn_004bd431 );
}

// The tVisNotifiee part's thunk to the deleting destructor, compiler-made.
// FUNCTION: STARFLEETOP 0x005e469e ??_EtMetaMapControl@@WBBA@AEPAXI@Z
//
