#define tvectormath_destructor	// MATCH-ONLY: for the exit registration of gMatrix_00917250
#include <stdlib.h>
#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tReconnector.h"
#include "unsorted/tEntityConnector.h"
// The functions 0x004961be..0x0049639c are tEntityConnector's (0x00496330 allocates one, 0x1c4
// bytes, with its constructor 0x004960ba); the class, its tValueI<tString> values at +0x28 and
// the record it holds at +0x1c0 are in unsorted/tEntityConnector.h; empty lines keep the line
// numbers.















































// FUNCTION: STARFLEETOP 0x004961be
tString tEntityConnector::fn_004961be(long val)
{
	tString s;
	return s.mAppendInt32s(val, 1);
}

// FUNCTION: STARFLEETOP 0x00496214
int tEntityConnector::fn_00496214( tString s )
{
	return atoi(s.mCharStr());
}

// The flags are tested as a whole word: the compiler narrows the test to the byte at +0x19, but
// with a byte member there it sets up an ebp frame and keeps the counter on the stack.
// FUNCTION: STARFLEETOP 0x00496253
void tEntityConnector::fn_00496253()
{
	fn_00496253_record *record = field_1c0;
	if( record->m18 & 0x400 )
	{
		for( int i = 0; i < 6; i++ )
		{
			record->m1bc[i] = fn_00496214( field_28[i] );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0049629b
void tEntityConnector::fn_0049629b( fn_00496253_record *record )
{
	field_1c0 = record;
	if( record && ( record->m19 & 4 ) )
	{
		for( int i = 0; i < 6; i++ )
		{
			field_1a8[i] = record->m1bc[i];
			field_28[i] = fn_004961be( field_1a8[i] );
		}
	}
}

extern char g_0084ebf8[];
void fn_004d3592( tReconnector *object, char *value );

#include "unsorted/fn_00496330_object.h"














// FUNCTION: STARFLEETOP 0x00496330
fn_00496330_object::fn_00496330_object()
{
	fn_004d3592( &m04, g_0084ebf8 );
	m00 = new tEntityConnector;
	m00->fn_0049639c();
}

// FUNCTION: STARFLEETOP 0x0049639c
void tEntityConnector::fn_0049639c()
{
	fn_00482c00( &field_28[0], "influence1" );
	fn_00482c00( &field_28[1], "influence2" );
	fn_00482c00( &field_28[2], "influence3" );
	fn_00482c00( &field_28[3], "influence4" );
	fn_00482c00( &field_28[4], "influence5" );
	fn_00482c00( &field_28[5], "influence6" );
}

// FUNCTION: STARFLEETOP 0x0049640b
fn_00496330_object::~fn_00496330_object()
{
	if( m00 )
	{
		delete m00;
		m00 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00496462
void fn_00496330_object::fn_00496462( fn_00496253_record *record )
{
	m00->fn_0049629b( record );
	m04.fn_00671880( m00 );
}

// FUNCTION: STARFLEETOP 0x0049647e
void fn_00496330_object::fn_0049647e()
{
	m00->fn_00496253();
}

#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

// FUNCTION: STARFLEETOP 0x0049649a
// FUNCTION: STARFLEETOP 0x004964ab
tMatrix gMatrix_00917250;

// HYPOTHESIS: the Federation reticle's texture coordinates, from pixel positions held in
// constants (also the tables tFederationRedicle.cpp and tFederationOutlinedRedicle.cpp read).
extern const float g_00796d60;
extern const float g_007a08f4;
extern const float g_007a08f8;
extern const float g_007a08fc;
extern const float g_007a0900;
extern const float g_007a0904;
extern const float g_007a0910;
extern const float g_007a0914;
extern const float g_007a0918;
extern const float g_007a091c;
extern const float g_007a0920;
extern const float g_007a0924;
extern const float g_007a0928;
extern const float g_007a092c;

#define g_00917298_VALUE { fn_005050e2( g_00796d60 ), fn_005050e2( g_007a08fc ), fn_005050e2( g_007a08f8 ), fn_005050e2( g_007a08f4 ) }
// FUNCTION: STARFLEETOP 0x004964c2
float g_00917298[4] = g_00917298_VALUE;

#define g_009172a8_VALUE { { fn_005050e2( g_00796d60 ), fn_005050e2( g_007a0904 ) }, { fn_005050e2( g_007a08f8 ), fn_005050e2( g_007a0900 ) } }
// FUNCTION: STARFLEETOP 0x0049651a
tPoint2 g_009172a8[2] = g_009172a8_VALUE;

// HYPOTHESIS: the bars' colour of the Federation reticle.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917240_VALUE tPoint3( fn_005050e2( 0.0f ), fn_005050e2( 89.0f ), fn_005050e2( 187.0f ) )
// FUNCTION: STARFLEETOP 0x00496572
tPoint3 g_00917240 = g_00917240_VALUE;

#define g_009172b8_VALUE { { fn_005050e2( g_007a091c ), fn_005050e2( g_007a0918 ) }, { fn_005050e2( g_007a0914 ), fn_005050e2( g_007a0910 ) } }
// FUNCTION: STARFLEETOP 0x004965c2
float g_009172b8[2][2] = g_009172b8_VALUE;

#define g_009172c8_VALUE { { fn_005050e2( g_007a092c ), fn_005050e2( g_007a0928 ) }, { fn_005050e2( g_007a0924 ), fn_005050e2( g_007a0920 ) } }
// FUNCTION: STARFLEETOP 0x0049661a
float g_009172c8[2][2] = g_009172c8_VALUE;

extern const float g_007a08d0;

// HYPOTHESIS: the size of the Federation reticle's brackets, at first the largest.
// FUNCTION: STARFLEETOP 0x00496672
float g_00917238 = g_007a08d0;

// HYPOTHESIS: a free function at 0x0069b0e0 returning a float on the FPU stack (a random value).
float frand();

#include "unsorted/fn_004966e7_object.h"
#include "unsorted/tFederationRedicle.h"












// HYPOTHESIS: the Federation reticle object.
// FUNCTION: STARFLEETOP 0x00496682
tFederationRedicle g_00917170;

// FUNCTION: STARFLEETOP 0x0049668c
tFederationRedicle::tFederationRedicle()
{
}

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_004966dc()
{
	return &g_00917170;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004966dc_value fn_emit_004966dc()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x004966dc
tTargetRedicle* g_00917168 = fn_emit_004966dc_value;

// FUNCTION: STARFLEETOP 0x004966e7
fn_004966e7_object::fn_004966e7_object()
{
	m00 = frand();
	float r = frand() * 0.25f;
	m04 = r + r - 0.25f;
}

extern float gObject_0092f61c;
extern float g_0091a22c;

// FUNCTION: STARFLEETOP 0x0049670b
void fn_004966e7_object::fn_0049670b()
{
	float phase = ( gObject_0092f61c - g_0091a22c ) * m04 + m00;
	float f = phase - (int)phase;
	m08 = f;
	if( f < 0.0f )
		m08 = f + 1.0f;
}

#include "unsorted/fn_0049674e_object.h"













// HYPOTHESIS: two float globals read at run time; their difference is about 0.025 (Ghidra's
// 0.025000006) and 0x007a08e8 holds 0.35, so 0x007a08e4 is likely 0.375 (a maximum and a minimum).
extern float g_007a08e4;
extern float g_007a08e8;

// FUNCTION: STARFLEETOP 0x0049674e
fn_0049674e_object::fn_0049674e_object()
{
	m00 = 0;
	m04 = 0.0f;
	float range = g_007a08e4 - g_007a08e8;
	m0c = frand();
	float r = frand() * range;
	m08 = r + r - range;
	if( m08 > 0.0f )
		m08 += g_007a08e8;
	else
		m08 -= g_007a08e8;
}

// HYPOTHESIS: 0x007a08ec holds 5.0 (a period in seconds); 0x0085366c is the previous frame's time.
extern float g_007a08ec;
extern float g_0085366c;

// FUNCTION: STARFLEETOP 0x004967a5
void fn_0049674e_object::fn_004967a5()
{
	if( gObject_0092f61c - m04 > g_007a08ec )
	{
		m04 = gObject_0092f61c - frand() * g_007a08ec;
		m00 = !m00;
	}
	if( !m00 )
	{
		float range = g_007a08e4 - g_007a08e8;
		m0c += ( gObject_0092f61c - g_0085366c ) * m08;
		if( m0c < 0.0f )
		{
			m0c = 0.0f;
			m08 = frand() * range;
			m08 += g_007a08e8;
		}
		else if( m0c > 1.0f )
		{
			m0c = 1.0f;
			m08 = -( frand() * range );
			m08 -= g_007a08e8;
		}
	}
}

// HYPOTHESIS: the object held by the global at 0x008cc620; its third virtual loads a texture
// by file name and returns a handle.
class fn_008cc620_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual long vfunction2( const char *name, long a, long b, long c );
};

extern fn_008cc620_object *g_008cc620;
extern char g_009172dc;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084ec54[3];

// FUNCTION: STARFLEETOP 0x00496853
void fn_00496853()
{
	if( !g_009172dc )
	{
		g_0084ec54[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084ec54[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084ec54[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009172dc = 1;
}
