// tState_Namespace_Tactical__tState_Tactical.cpp: the tactical (in-mission) game state.
// Evidence:  class (RTTI; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_all_members
#define tObject_00413a8d_arg_vfunction14_scale
#define fn_004b550b_owner_fn_004b5776_member
// MATCH-ONLY: before the headers that declare tNetMsg as a class, which hides the struct's tMapItem.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tReconnector.h"
#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_00496330_object.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tVisObject.h"
#include "Common/Thread/ThreadPool.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// HYPOTHESIS: the objects at 0x00918838 to 0x00918860 each have a slot 1 that releases the
// object and returns the new pointer value.
class fn_00918838_object
{
public:
	virtual void vfunction0();
	virtual fn_00918838_object *vfunction1();
};

// The type of the mouse at 0x00898c24 is declared in unsorted/tState_Tactical.h.
#include "unsorted/fn_00919f00_object.h"















// HYPOTHESIS: the object at 0x00969088, slot 1 takes nothing.
class fn_00969088_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
};

// The class of the object at 0x0084b47c is in unsorted/fn_0084b47c_object.h; empty lines keep the
// line numbers.
#include "unsorted/fn_0084b47c_object.h"
























// HYPOTHESIS: the state's viewport rectangle (field_1e0), whose sizes are never negative.
struct fn_004ab70a_Rect
{
	int Width() const { int width = right - left; return width >= 0 ? width : 0; }
	int Height() const { int height = bottom - top; return height >= 0 ? height : 0; }
	int left;
	int top;
	int right;
	int bottom;
};



// MATCH-ONLY: 0x005d80e0 is claimed as a free function; 0x004b9a3a calls it with this in ecx.
void fn_005d80e0( void * );
typedef void (__fastcall *fn_005d80e0_Call)( void * );

extern fn_00918838_object *g_00918838;
extern fn_00918838_object *g_0091883c;
extern fn_00918838_object *g_00918840;
extern fn_00918838_object *g_00918844;
extern fn_00918838_object *g_00918848;
extern fn_00918838_object *g_0091884c;
extern fn_00918838_object *g_00918850;
extern fn_00918838_object *g_00918854;
extern fn_00918838_object *g_00918858;
extern fn_00918838_object *g_0091885c;
extern fn_00918838_object *g_00918860;
extern fn_00969088_object *g_00969088;
extern fn_0084b47c_object *g_0084b47c;
// The type of the object at 0x00919b44 is declared in unsorted/tState_Tactical.h.











// fn_0092f478_object is declared in unsorted/tState_Tactical.h.









// fn_004bc3e1_owner is declared in unsorted/fn_004bc3e1_owner.h.
#include "unsorted/fn_004bc3e1_owner.h"





// fn_004b05f8_owner is declared in unsorted/tState_Tactical.h.






extern fn_0092f478_object g_0092f478;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_0092f570;
extern tMatrix gMatrix_0092f528;
extern int g_00850bd4;
extern char g_b00850b62;
extern char g_b008930a2;


// MATCH-ONLY: tObject_00918888 declares slots 4 to 6 as void and nullary; the calls here need
// slot 4 to return a matrix, slot 5 an int and slot 6 to take a point and return a truth value.
class fn_00918888_slots
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual tMatrix *vfunction4();
	virtual int vfunction5();
	virtual bool vfunction6( tPoint3 *point );
	virtual void vfunction7();
	virtual int vfunction8();
};

// MATCH-ONLY: fn_00967af4_type declares its slot 1 (offset 4) without the view it takes here.
class fn_00967af4_slots
{
public:
	virtual void vfunction1();
	virtual void vfunction2( int *view );
};

extern class fn_00967af4_type *g_00967af4;
class fn_00509aaf_View;
void fn_00509aaf( fn_00509aaf_View *view );
#include "unsorted/fn_0050a25d.h"
void fn_004ecfb3( tView3D *view );
void fn_00509e09( fn_00509aaf_View *view, char arg );	// MATCH-ONLY: the claim's type; 0x004b9a3a passes a tPoint3

unsigned int fn_0046aa46();
void fn_0046aa58();
void fn_0050c6f5();
#include "unsorted/fn_00510a85_object.h"
void fn_004d3e88();
void fn_004af94b();
#include "unsorted/fn_0052ea0a.h"
bool fn_00434584();

extern "C" __declspec( dllimport ) unsigned long __stdcall timeGetTime();
extern "C" __declspec( dllimport ) void __stdcall Sleep( unsigned long ms );

extern unsigned char g_009186c0;
extern unsigned char g_009186c1;
extern unsigned char g_009186c2;
extern unsigned char g_009186c3;
extern unsigned char g_009186c4;
extern unsigned char g_009186c5;
extern unsigned char g_009186c6;
extern unsigned char g_009186c7;
extern int g_009186bc;

// The tables slot 1 indexes by the player's race. HYPOTHESIS: the first three are colours; the
// fourth holds 16-bit colour values, which 0x0067d030 stores in a global of the visual objects.
extern tPoint3 g_009183c0[];
extern tPoint3 g_009184c0[];
extern tPoint3 g_009185c0[];
extern const int g_007a12ec[];

// Names slot 1 writes the screen width into, after the underscore.
extern char g_00850b70[];	// "G_ViewportScene_XXXXXXXXXXXXXXXXX"
extern char g_00850b94[];	// "ViewportScene_XXXXXXXXXXXXXXXXX"
extern char g_00c38458;		// "ASCIICharacterSet"
extern const char *g_00850bd0;	// "SelectGame"
extern int gValue_0090b670;
extern long g_00918734;

void fn_004be81f( int arg );
// HYPOTHESIS: stores a colour in 0x00c692d4. It lies among tObjBase's functions and takes a value
// of the race table above, so the symbol table's tFile::gSetFileCallback is not its name.
void fn_0067d030( int colour );
int fn_0046abb9();
void fn_004d32ef( long arg1, long arg2, long arg3 );
bool fn_004d31b2( long arg1, long arg2 );
void fn_0050c715();
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
char fn_0040503b( const std::string& param_1, char* param_2 );
void fn_004ab4f3( float *rgb );
void fn_004ab5c6( float *rgb );
void __fastcall fn_004ab4c3( int *self, int unused, int *other );

// MATCH-ONLY: 0x004ab4c3 is claimed as a free __fastcall function with a dummy edx argument, which
// would load edx here; the original calls it as a member of the rectangle.
typedef void (fn_004b7f9e_Rect::*tRectClip)( int *other );
inline tRectClip RectClip( void (__fastcall *function)( int *, int, int * ) )
{
	union
	{
		void (__fastcall *function)( int *, int, int * );
		tRectClip member;
	} clip;
	clip.function = function;
	return clip.member;
}

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004aae0f
tState_Tactical::tState_Tactical()
	// MATCH-ONLY: 0x004afd4d is most likely field_360's own constructor; it is claimed as a free
	// function, so it is called here, between the matrices and the first array.
	: field_410( ( fn_004afd4d( field_360 ), (field_410.*fn_004afa40_Array::Constructor( fn_004afa1c ))( 40 ) ) ),
	field_41c( (field_41c.*fn_004afa40_Array::Constructor( fn_004afa1c ))( 40 ) ),
	field_428( (field_428.*fn_004afa40_Array::Constructor( fn_004afb43 ))( 40 ) ),
	field_434( (field_434.*fn_004afa40_Array::Constructor( fn_004afb43 ))( 40 ) ),
	field_440( (field_440.*fn_004afa40_Array::Constructor( fn_004afc63 ))( 40 ) ),
	field_44c( (field_44c.*fn_004afa40_Array::Constructor( fn_004afbc4 ))( 40 ) ),
	field_458( (field_458.*fn_004afa40_Array::Constructor( fn_004afb43 ))( 40 ) )
{
	field_240 = 0;
	field_244 = 0;
	field_248 = 0;
	field_24c.mSet( 0.0f, 0.0f, 0.0f );
	field_258 = 0;
	field_274 = -1;
	int *rect = field_25c;
	rect[0] = 0;
	rect[1] = 0;
	rect[2] = 0;
	rect[3] = 0;
	field_290 = -1;
	rect = field_278;
	rect[0] = 0;
	rect[1] = 0;
	rect[2] = 0;
	rect[3] = 0;
	g_009186c6 = 0xff;
	g_009186c5 = 0xff;
	g_009186c4 = 0xff;
	g_009186c7 = 0xff;
	g_009186c2 = 0xff;
	g_009186c1 = 0xff;
	g_009186c0 = 0xff;
	g_009186c3 = 0xff;
	field_480 = 0;
	g_009186bc = 1;
	field_48e = 0;
	for ( int i = 0; i < 4; i++ )
		field_498[i] = -1;
	field_490 = 0.0f;
	field_494 = 0.0f;
	field_4ac = 0;
}

// FUNCTION: STARFLEETOP 0x004aaff9
// FUNCTION: STARFLEETOP 0x004ab015
tState_Tactical::~tState_Tactical()
{
	// HYPOTHESIS: the object at 0x00919b44 is owned by the state and deleted with it.
	if ( g_00919b44 )
		delete g_00919b44;
}

// FUNCTION: STARFLEETOP 0x004ab0f1
bool tState_Tactical::vfunction2()
{
	tThreadPool::Instance()->SetMemoryChecking( false );
	field_4a8 = g_p008cc580->vfunction5( "Sound", "CollisionAlert", 0 );
	field_484 = -1;
	(&field_478)->vfunction6( (int) "Standard" );
	fn_004be81f( gObject_0092deb4->vfunction39() );
	fn_004af80d();
	c_0046aa10_message msg;
	msg.id = 0x10129;
	fn_004bc7d7( &msg );
	fn_004b550b_owner *panels = new fn_004b550b_owner( this );
	field_244 = (int) panels;
	panels->fn_004b4482();
	field_248 = (int) new fn_00496330_object;
	field_1ac.fn_004bc282( 500.0f, 1000 );
	field_0c.fn_004b0016( (float *) &g_009185c0[ gObject_0092deb4->vfunction39() ] );
	fn_004ab4f3( (float *) &g_009184c0[ gObject_0092deb4->vfunction39() ] );
	fn_004ab5c6( (float *) &g_009183c0[ gObject_0092deb4->vfunction39() ] );
	fn_0067d030( g_007a12ec[ gObject_0092deb4->vfunction39() ] );
	// The accessor hands the current view back as an integer.
	tView3D *view = (tView3D *) fn_0046aa46();
	if ( view )
	{
		int width;
		int height;
		int *w = &width;	// MATCH-ONLY: naming width before the call makes the sum below load it first
		view->mGetViewport( w, &height, &field_1e0[0], &field_1e0[1] );
		field_1e0[2] = width + field_1e0[0];
		field_1e0[3] = height + field_1e0[1];
		tRect r;
		r.left = (short) field_1e0[0];
		r.top = (short) field_1e0[1];
		r.right = (short) field_1e0[2];
		r.bottom = (short) field_1e0[3];
		char name[80];
		sprintf( name, "t%%viewport%d", fn_0046abb9() );
		fn_004d32ef( (long) name, (long) &r, 0 );
		fn_004b7f9e_Rect rect;
		rect.left = r.left;
		rect.top = r.top;
		rect.right = r.right;
		rect.bottom = r.bottom;
		(rect.*RectClip( fn_004ab4c3 ))( field_1e0 );
		fn_004b97cc( (int *) &rect );
	}
	( (tCameraMgr *) gObject_00918888 )->vfunction2( 2 );
	fn_0050c715();
	switch ( gObject_0092deb4->vfunction39() )
	{
	case 0:
		g_0084b47c->vfunction10( 0x59 );
		break;
	case 1:
		g_0084b47c->vfunction10( 0x5a );
		break;
	case 2:
		g_0084b47c->vfunction10( 0x5b );
		break;
	case 3:
		g_0084b47c->vfunction10( 0x5d );
		break;
	case 4:
		g_0084b47c->vfunction10( 0x5c );
		break;
	case 5:
		g_0084b47c->vfunction10( 0x5e );
		break;
	case 6:
		g_0084b47c->vfunction10( 0x5f );
		break;
	case 7:
		g_0084b47c->vfunction10( 0x60 );
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		g_0084b47c->vfunction10( 0x59 );
		break;
	default:
		g_0084b47c->vfunction10( 0x59 );
		break;
	}
	field_474 = 0;
	field_464 = 0.0f;
	field_468 = g_00850bd0;
	field_470 = 0;
	field_480 = gValue_0090b670 == 2;
	char *number;
	if ( g_00c38458 )
		number = strchr( g_00850b70, '_' );
	else
		number = strchr( g_00850b94, '_' );
	if ( number )
	{
		char digits[32];
		_itoa( fn_0046abb9(), digits, 10 );
		strcpy( number + 1, digits );
		if ( g_00c38458 )
			fn_004d31b2( (long) g_00850b70, 0 );
		else
			fn_004d31b2( (long) g_00850b94, 0 );
	}
	field_48c = 0;
	field_48d = 0;
	field_488 = 2;
	g_00918734 = 0;
	C_0052ccf9 *record = gObject_0096ed60.fn_0052ccf9();
	if ( record && fn_0040503b( *(std::string *) record->m_1508, "Pass the Tribbles" ) )
		g_00918734 = 1;
	return true;
}

}	// namespace tState_Namespace_Tactical

// HYPOTHESIS: a member of an int rectangle {left, top, right, bottom}: it grows the first two
// fields and shrinks the last two toward the rectangle given.
// FUNCTION: STARFLEETOP 0x004ab4c3
void __fastcall fn_004ab4c3( int *self, int unused, int *other )
{
	if ( self[0] < other[0] )
		self[0] = other[0];
	if ( self[1] < other[1] )
		self[1] = other[1];
	if ( self[2] > other[2] )
		self[2] = other[2];
	if ( self[3] > other[3] )
		self[3] = other[3];
}

extern unsigned char g_009186c4;
extern unsigned char g_009186c5;
extern unsigned char g_009186c6;
extern unsigned char g_009186c7;

#define TACT_CLAMP01( x ) ( ( ( ( x ) > 0.0f ? ( x ) : 0.0f ) < 1.0f ) ? ( ( x ) > 0.0f ? ( x ) : 0.0f ) : 1.0f )

extern unsigned char g_009186c0;
extern unsigned char g_009186c1;
extern unsigned char g_009186c2;
extern unsigned char g_009186c3;

#define TACT_CLAMP01G( x ) ( ( ( ( x ) > zero ? ( x ) : 0.0f ) < 1.0f ) ? ( ( x ) > zero ? ( x ) : 0.0f ) : 1.0f )

// HYPOTHESIS: sets a global colour from three floats in 0..1 (red, green, blue).
// FUNCTION: STARFLEETOP 0x004ab4f3
void __cdecl fn_004ab4f3( float *rgb )
{
	g_009186c6 = (unsigned char)( TACT_CLAMP01( rgb[0] ) * 255.0f );
	g_009186c5 = (unsigned char)( TACT_CLAMP01( rgb[1] ) * 255.0f );
	g_009186c4 = (unsigned char)( TACT_CLAMP01( rgb[2] ) * 255.0f );
	g_009186c7 = 0xff;
}

// FUNCTION: STARFLEETOP 0x004ab5c6
void __cdecl fn_004ab5c6( float *rgb )
{
	float zero = 0.0f;
	g_009186c2 = (unsigned char)( TACT_CLAMP01G( rgb[0] ) * 255.0f );
	g_009186c1 = (unsigned char)( TACT_CLAMP01G( rgb[1] ) * 255.0f );
	g_009186c0 = (unsigned char)( TACT_CLAMP01G( rgb[2] ) * 255.0f );
	g_009186c3 = 0xff;
}

// FUNCTION: STARFLEETOP 0x004ab699
void __cdecl fn_004ab699( unsigned char *rgba )
{
	rgba[2] = g_009186c2;
	rgba[1] = g_009186c1;
	unsigned char r = g_009186c0;
	rgba[3] = 0xff;
	rgba[0] = r;
}

#include "unsorted/fn_009199c8_object.h"















extern fn_009199c8_object *g_009199c8;
extern int g_009186bc;

// FUNCTION: STARFLEETOP 0x004ab6bc
void __cdecl fn_004ab6bc( int kind )
{
	switch ( kind )
	{
	case 0:
		g_009186bc = 0;
		g_009199c8->vfunction9( 0 );
		break;
	case 1:
		g_009186bc = 1;
		g_009199c8->vfunction9( 1 );
		break;
	case 2:
		g_009186bc = 2;
		g_009199c8->vfunction9( 3 );
		break;
	}
}

// MATCH-ONLY: 0x00434584 and 0x004af94b are claimed as free functions that take nothing; slot 4
// (0x004ab70a) loads an object into ecx for each.
typedef bool (tNetControl::*tNetControlFlag)();
inline tNetControlFlag NetControlFlag( bool (*function)() )
{
	union
	{
		bool (*function)();
		tNetControlFlag member;
	} flag;
	flag.function = function;
	return flag.member;
}

typedef void (tState_Namespace_Tactical::tState_Tactical::*tStateMember)();
inline tStateMember StateMember( void (*function)() )
{
	union
	{
		void (*function)();
		tStateMember member;
	} state;
	state.function = function;
	return state.member;
}

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004ab70a
bool tState_Tactical::vfunction4()
{
	field_470 = 0;
	g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
	if ( g_00918838 )
		g_00918838 = g_00918838->vfunction1();
	if ( g_0091883c )
		g_0091883c = g_0091883c->vfunction1();
	if ( g_00918840 )
		g_00918840 = g_00918840->vfunction1();
	if ( g_00918844 )
		g_00918844 = g_00918844->vfunction1();
	if ( g_00918848 )
		g_00918848 = g_00918848->vfunction1();
	if ( g_0091884c )
		g_0091884c = g_0091884c->vfunction1();
	if ( g_00918850 )
		g_00918850 = g_00918850->vfunction1();
	if ( g_00918854 )
		g_00918854 = g_00918854->vfunction1();
	if ( g_00918858 )
		g_00918858 = g_00918858->vfunction1();
	if ( g_0091885c )
		g_0091885c = g_0091885c->vfunction1();
	if ( g_00918860 )
		g_00918860 = g_00918860->vfunction1();
	g_00969088->vfunction1();
	g_0084b47c->vfunction11();
	Sleep( 5000 );
	fn_0050c6f5();
	g_0084b47c->vfunction20( 100.0, 0 );
	unsigned long start = timeGetTime();
	while ( g_0084b47c->vfunction5() && timeGetTime() - start < 5000 )
		Sleep( 1 );
	g_0084b47c->vfunction19( 0x1c );
	g_p0096d5d8->fn_004adc89();
	tView3D *view = (tView3D *) fn_0046aa46();
	if ( view )
	{
		if ( ( (fn_004ab70a_Rect *) field_1e0 )->Width() != 0 )
			view->mSetViewport( ( (fn_004ab70a_Rect *) field_1e0 )->Width(), ( (fn_004ab70a_Rect *) field_1e0 )->Height(), field_1e0[0], field_1e0[1] );
	}
	fn_004d3e88();
	if ( field_244 )
	{
		delete (fn_004b550b_owner *) field_244;
		field_244 = 0;
	}
	if ( field_248 )
	{
		delete (fn_00496330_object *) field_248;
		field_248 = 0;
	}
	(this->*StateMember( fn_004af94b ))();
	switch ( gObject_0092deb4->vfunction39() )
	{
	case 0:
	case 16:
		g_00898c24->vfunction9( "starrow" );
		break;
	case 1:
		g_00898c24->vfunction9( "dktagh" );
		break;
	case 2:
		g_00898c24->vfunction9( "rom3" );
		break;
	case 3:
		g_00898c24->vfunction9( "lyran" );
		break;
	case 4:
		g_00898c24->vfunction9( "hydran" );
		break;
	case 5:
		g_00898c24->vfunction9( "gorn" );
		break;
	case 6:
		g_00898c24->vfunction9( "isc" );
		break;
	case 7:
		g_00898c24->vfunction9( "mirak" );
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		g_00898c24->vfunction9( "orion" );
		break;
	default:
		g_00898c24->vfunction9( "arrow" );
		break;
	}
	fn_0052ea0a();
	if ( (gNetControl.*NetControlFlag( fn_00434584 ))() )
	{
		gNetControl.fn_00431821();
		fn_0046aa58();
	}
	return true;
}

}	// namespace tState_Namespace_Tactical

// FUNCTION: STARFLEETOP 0x004aba3c
void __cdecl fn_004aba3c( char value )
{
	g_b00850b62 = value;
}

// FUNCTION: STARFLEETOP 0x004aba46
void __cdecl fn_004aba46()
{
	fn_004aba3c( 0 );
}

#include "unsorted/tObject_0090b730.h"

// HYPOTHESIS: pointers to the names of the states, held in variables.
extern const char *g_00850bd0;
extern const char *g_00850bc4;
extern int gValue_0090b670;

namespace tState_Namespace_Tactical
{

// FUNCTION: STARFLEETOP 0x004aba4f
void tState_Tactical::fn_004aba4f()
{
	const char *name;
	if ( gObject_0092deb4->vfunction57() )
	{
		int state = gObject_0090b730.fn_0060ca4f();
		if ( state != 0 )
		{
			if ( state <= 0 )
				return;
			if ( state > 5 )
				return;
			field_468 = g_00850bc4;
			name = g_00850bc4;
		}
		else
		{
			field_468 = g_00850bd0;
			return;
		}
	}
	else
	{
		int state = gObject_0090b730.fn_0060ca4f();
		if ( state != 0 )
		{
			if ( state > 0 && state <= 5 )
				field_468 = g_00850bc4;
		}
		else
		{
			if ( gValue_0090b670 != 2 )
				field_468 = g_00850bd0;
			else
				field_468 = "FilmRoom";
		}
		name = field_468;
	}
	field_46c = name;
}

}	// namespace tState_Namespace_Tactical

// MATCH-ONLY: tIndividualShipSystem.h declares the object at 0x0084b47c with another class than the
// states do; nothing below uses it, so its declaration gets a name of its own here.
#define g_0084b47c g_0084b47c_of_ship_systems
#include "unsorted/tIndividualShipSystem.h"
#undef g_0084b47c
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tHelpMgr_Base.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tNetMsg_kSendVoice.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/fn_0043249c_owner.h"
#include "unsorted/fn_004572d6_Object.h"
#include "unsorted/fn_004b62e8_owner.h"
#include "unsorted/fn_004b62f5_owner.h"
#include "unsorted/fn_004b634c_owner.h"
#include "unsorted/fn_004b6359_owner.h"
#include "unsorted/fn_00510f11_object.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/Object_004c5b85.h"
#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"

class fn_004a7639_Object;

extern tEntityMgr g_008e1060;
extern tScrollText_Base *g_0096908c;
extern tHelpMgr_Base *g_009252b4;
extern double g_00c7c148;	// the current time
extern const unsigned char g_007a12d8[4];	// HYPOTHESIS: a text's colour, as the next one
extern const unsigned char g_007a12dc[4];
extern const char *g_00850bb4;	// HYPOTHESIS: the name of the quit panel, and of the campaign's
extern const char *g_00850bb8;
extern const char *g_00850bbc;	// HYPOTHESIS: names of states
extern const char *g_00850bc0;
extern const char *g_00850bcc;
extern int g_00850bd8[];	// the "CameraRadio" value of each camera

char fn_0045c701();
tObject_00413a8d_arg *fn_0042f39a( const char *aName );
void fn_004d3306( long arg1 );
void fn_004d32c4( const char *arg1 );
bool fn_004d31ed( const char *arg1, int arg2, void *arg3, int arg4, int arg5 );
long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
long fn_004d3564( const char *arg1, const char *arg2, int arg3 );
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004b2f6c();
void fn_00469e34();
void fn_00469e3e( int param_1 );
bool fn_0046a9e2();
char fn_0046a9f3();
void fn_004ad78d();
void fn_0048f0d6();
void fn_0048f689( fn_004a7639_Object *aObject );
int __fastcall fn_004b94dc( void *self );
bool fn_0046a62d( char *param_1 );
void fn_0046a741();
void fn_004bb2af();
void fn_004bb2e3();
void fn_004bb317();
void fn_004bb34b();
void fn_004bb37f();
void fn_004bb44b();
void fn_004bb511();
void fn_004bb553();
void fn_004bb583();
void fn_004bb5d6();
void fn_004bb629();
void fn_004bb664();
void fn_004bb696();
void fn_004bb719();
void fn_004bb7cb();
void __stdcall fn_004bb878( int param_1 );
void __stdcall fn_004bb8d9( int param_1 );
void fn_004bbab9();
void fn_004bbb17();
void fn_004bbb3f();
void fn_004bbb67();
void fn_004bbb8f();
void fn_004bbbc6();
void __stdcall fn_004bbcc1( int param_1 );
void __stdcall fn_004bbda1( int param_1 );

// MATCH-ONLY: as StateMember, for the claimed __stdcall functions of one argument that the update
// (0x004abadd) calls with the state in ecx.
typedef void (tState_Namespace_Tactical::tState_Tactical::*tStateMemberInt)( int );
inline tStateMemberInt StateMemberInt( void (__stdcall *function)( int ) )
{
	union
	{
		void (__stdcall *function)( int );
		tStateMemberInt member;
	} state;
	state.function = function;
	return state.member;
}

// MATCH-ONLY: 0x00469e2a is claimed as a member that returns nothing; the update calls it without
// an object and tests al.
typedef bool (*tStateTest)();
inline tStateTest StateTest( void (tGameState::*function)() )
{
	union
	{
		void (tGameState::*function)();
		tStateTest test;
	} state;
	state.function = function;
	return state.test;
}

// The systems of a ship, whose class the ship's own header does not know.
#define TACT_SYSTEMS( ship ) ( (tShipSystems *)( (tEntityShip *)( ship ) )->field_ad4 )

// The player's ship says a voice message to the ship it has as its target, or to that ship's
// player.
#define TACT_SEND_VOICE( voice ) \
	{ \
		tEntity *player = g_008e1060.mGetPlayersControledEntity(); \
		if ( player ) \
		{ \
			int targetID = player->vfunction12(); \
			if ( g_008e1060.mFindID( targetID ) ) \
			{ \
				tNetMsg_kSendVoice voiceMsg; \
				voiceMsg.field_c = 1; \
				voiceMsg.field_4 = targetID; \
				voiceMsg.field_8 = ( (fn_00510f11_object *)g_p0096d5d8 )->fn_00510f11( voice, gObject_0092deb4->vfunction39() ); \
				( (tEntityShip *)player )->fn_00419e4a( voice ); \
				gNetControl.mQueueMsg( &voiceMsg, 0x67, g_008e1060.fn_0042370f( targetID ), voiceMsg.field_4, -1.0 ); \
			} \
		} \
	}

// Opens the panel of one of the player's ship systems while the interface shows its usual one.
#define TACT_SHOW_SYSTEM( slot ) \
	{ \
		tEntity *player = g_008e1060.mGetPlayersControledEntity(); \
		if ( player ) \
		{ \
			int system = TACT_SYSTEMS( player )->slot(); \
			if ( system && !( (fn_004b550b_owner *)field_244 )->m_fc && ( (fn_004b550b_owner *)field_244 )->m_100 == 1 ) \
				fn_0048f689( (fn_004a7639_Object *)system ); \
		} \
	}

namespace tState_Namespace_Tactical
{

// The update of each frame: starts the mission once every player is ready, then takes the waiting
// messages (keys, mouse, controls) and acts on each.
// HYPOTHESIS: not exact in one call, case 0x10011's vfunction5 of the ship's systems (+0x755): the
// original has the pointer in eax and copies it to ecx, a dummy edx argument stands in its place.
// FUNCTION: STARFLEETOP 0x004abadd
void tState_Tactical::vfunction3()
{
	double delay = 0.0;
	if ( !field_48c )
	{
		if ( !fn_0045c701() )
		{
			if ( field_488 >= 2 )
			{
				if ( !g_00918838 )
					g_00918838 = (fn_00918838_object *)fn_0042f39a( "assets/models/xmn/xmn.mod" );
				if ( !g_0091883c )
					g_0091883c = (fn_00918838_object *)fn_0042f39a( "assets/models/xwp/xwp.mod" );
				if ( !g_00918840 )
					g_00918840 = (fn_00918838_object *)fn_0042f39a( "assets/models/xsh/xsh.mod" );
				if ( !g_00918844 )
					g_00918844 = (fn_00918838_object *)fn_0042f39a( "assets/models/hft/hft.mod" );
				if ( !g_00918848 )
					g_00918848 = (fn_00918838_object *)fn_0042f39a( "assets/models/fft/fft.mod" );
				if ( !g_0091884c )
					g_0091884c = (fn_00918838_object *)fn_0042f39a( "assets/models/kft/kft.mod" );
				if ( !g_00918850 )
					g_00918850 = (fn_00918838_object *)fn_0042f39a( "assets/models/rft/rft.mod" );
				if ( !g_00918854 )
					g_00918854 = (fn_00918838_object *)fn_0042f39a( "assets/models/gft/gft.mod" );
				if ( !g_00918858 )
					g_00918858 = (fn_00918838_object *)fn_0042f39a( "assets/models/lft/lft.mod" );
				if ( !g_0091885c )
					g_0091885c = (fn_00918838_object *)fn_0042f39a( "assets/models/ift/ift.mod" );
				if ( !g_00918860 )
					g_00918860 = (fn_00918838_object *)fn_0042f39a( "assets/models/zft/zft.mod" );
			}
			field_488--;
			if ( field_488 == 0 )
			{
				if ( g_00c38458 )
					fn_004d3306( (long)g_00850b70 );
				else
					fn_004d3306( (long)g_00850b94 );
				if ( gNetControl.fn_00431c79() < 0 )
					field_48c = 1;
				else if ( gObject_0092deb4->vfunction57() )
				{
					tString text;
					fn_004cbd87( "JoinStatus", 5, text );
					g_0096908c->vfunction8( text.mWideStr(), (long)g_007a12d8 );
				}
			}
			return;
		}
		if ( field_488 != 0 )
		{
			if ( g_00c38458 )
				fn_004d3306( (long)g_00850b70 );
			else
				fn_004d3306( (long)g_00850b94 );
			field_488 = 0;
		}
		field_48c = 1;
	}

	(this->*StateMember( fn_004b2f6c ))();
	fn_004ad8c2();
	fn_004ada57();

	tEntity *ship = (tEntity *)g_008e1060.fn_0042496f( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() );
	if ( ship )
	{
		int alert = fn_004d338b( 0x1009b );
		if ( TACT_SYSTEMS( ship )->vfunction4() != alert )
		{
			switch ( alert )
			{
			case 0:
				TACT_SYSTEMS( ship )->vfunction5();
				break;
			case 1:
				TACT_SYSTEMS( ship )->vfunction6();
				break;
			case 2:
				TACT_SYSTEMS( ship )->vfunction8();
				break;
			}
		}
	}

	tEntity *controlled = g_008e1060.fn_004249c0( g_008e1060.mGetPlayersControledEntity() );
	if ( controlled )
	{
		tEntity *target = (tEntity *)g_008e1060.fn_0042496f( controlled->vfunction12() );
		if ( ( (tEntityShip *)controlled )->vfunction71( target ) > 12 )
		{
			c_0046aa10_message rangeMsg;
			rangeMsg.id = 0x10019;
			fn_0046aa2b( &rangeMsg );
			g_0096908c->vfunction6( "TargetRange", (long)g_007a12d8, -1.0f );
		}
	}

	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		if ( field_474 && ( msg.id < 0x10109 || msg.id > 0x1010e ) )
		{
			if ( msg.id != 0x10002 )
				break;
			msg.id = 0x1010c;
		}
		field_474 = 0;

		switch ( msg.id )
		{
		case 0x102:
		case 0x10001:
		case 0x10002:
		{
			int kind = gObject_0090b730.fn_0060ca4f();
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( kind == 5 && player && !player->fn_0041045f() )
				break;
			if ( !gObject_0092deb4->vfunction57() )
			{
				fn_00469e3e( 1 );
				field_474 = 1;
			}
			if ( field_48e )
			{
				int mode = gObject_0090b730.fn_0060ca4f();
				if ( mode != 4 && mode != 5 )
					fn_004d32c4( g_00850bb4 );
				else
					fn_004d32c4( g_00850bb8 );
				field_48e = 0;
			}
			else
			{
				int mode = gObject_0090b730.fn_0060ca4f();
				if ( mode != 4 && mode != 5 )
					fn_004d31ed( g_00850bb4, 0, 0, 640, 480 );
				else
					fn_004d31ed( g_00850bb8, 0, 0, 640, 480 );
				field_48e = 1;
			}
			break;
		}

		case 0x105:
			fn_004aba4f();
			if ( field_480 )
				fn_0046a62d( (char *)field_46c );
			else
				fn_0046a62d( (char *)field_468 );
			fn_0046a741();
			gNetControl.fn_00431bf8();
			return;

		case 0x106:
			fn_00469e34();
			break;

		case 0x206:
			if ( field_464 == 0.0 )
				delay = msg.m_04 * 1000000;
			// falls through
		case 0x204:
			if ( field_464 == 0.0 )
				field_464 = g_00c7c148 + delay;
			g_009252b4->fn_004c5035();
			break;

		case 0x207:
			if ( field_464 == 0.0 )
				delay = msg.m_04 * 1000000;
			// falls through
		case 0x205:
			if ( gObject_0092deb4->vfunction57() )
			{
				if ( (gNetControl.*NetControlFlag( fn_00434584 ))() )
				{
					gNetControl.fn_00431821();
					fn_0046aa58();
					return;
				}
				field_468 = g_00850bd0;
			}
			else
			{
				field_468 = g_00850bcc;
				field_46c = g_00850bcc;
			}
			if ( field_464 == 0.0 )
				field_464 = g_00c7c148 + delay;
			g_009252b4->fn_004c5035();
			break;

		case 0x10003:
			field_468 = g_00850bc0;
			gObject_0092deb4->vfunction108();
			fn_004ad78d();
			break;

		case 0x10004:
		case 0x10006:
			( (Object_004c5b85 *)g_00919b44 )->fn_004c5bdd();
			if ( fn_0046a9e2() )
			{
				if ( field_244 )
					( (fn_004b62e8_owner *)field_244 )->fn_004b62e8( 1 );
			}
			break;

		case 0x10005:
			if ( field_244 )
			{
				( (fn_004b62f5_owner *)field_244 )->fn_004b62f5( "" );
				( (fn_004b62e8_owner *)field_244 )->fn_004b62e8( 0 );
			}
			( (Object_004c5b85 *)g_00919b44 )->fn_004c5bdd();
			break;

		case 0x10007:
			( (tCameraMgr *)gObject_00918888 )->vfunction14( 1 );
			break;
		case 0x10009:
			( (tCameraMgr *)gObject_00918888 )->vfunction12( 1 );
			break;
		case 0x1000a:
			( (tCameraMgr *)gObject_00918888 )->vfunction12( -1 );
			break;
		case 0x1000b:
			( (tCameraMgr *)gObject_00918888 )->vfunction13( -1 );
			break;
		case 0x1000c:
			( (tCameraMgr *)gObject_00918888 )->vfunction13( 1 );
			break;
		case 0x10008:
			( (tCameraMgr *)gObject_00918888 )->vfunction14( -1 );
			break;
		case 0x1000e:
			fn_004baef4( -1.0f );
			break;
		case 0x1000d:
			fn_004baef4( 1.0f );
			break;

		case 0x10011:
		{
			msg.id = 0x100;
			( (fn_004b550b_owner *)field_244 )->fn_004b5776( &msg );
			switch ( fn_004d338b( 0x1009b ) )
			{
			case 1:
				(this->*StateMember( fn_004bb2e3 ))();
				break;
			case 2:
				(this->*StateMember( fn_004bb34b ))();
				break;
			}
			fn_004ad814( 0 );
			tEntity *own = (tEntity *)g_008e1060.fn_0042496f( ( (tObject_00525081 *)&g_008e1060 )->fn_00525081() );
			if ( own )
			{
				// MATCH-ONLY: systems->vfunction5() through its table (offset 0x10). The original loads
				// the pointer into eax and copies it to ecx, two bytes more than the plain call; the
				// dummy edx argument takes the same room, so the code after it keeps its place.
				typedef void (__fastcall *tSlot)( tShipSystems *, int );
				tShipSystems *systems = TACT_SYSTEMS( own );
				( *(tSlot **)systems )[4]( systems, 0 );
			}
			break;
		}

		case 0x1000f:
			msg.id = 0x100;
			( (fn_004b550b_owner *)field_244 )->fn_004b5776( &msg );
			switch ( fn_004d338b( 0x1009b ) )
			{
			case 2:
				(this->*StateMember( fn_004bb34b ))();
				break;
			}
			fn_004ad814( 1 );
			(this->*StateMember( fn_004bb2af ))();
			break;

		case 0x10010:
			msg.id = 0x100;
			( (fn_004b550b_owner *)field_244 )->fn_004b5776( &msg );
			fn_004ad814( 2 );
			(this->*StateMember( fn_004bb317 ))();
			fn_0048f0d6();
			break;

		case 0x10012:
			(this->*StateMember( fn_004bb37f ))();
			break;
		case 0x10013:
			if ( !fn_0046a9f3() )
				(this->*StateMemberInt( fn_004bbcc1 ))( 0 );
			else
				(this->*StateMemberInt( fn_004bbcc1 ))( 1 );
			break;

		case 0x10014:
			if ( !fn_0046a9f3() )
				fn_004bbed7( -1, 1 );
			else
				fn_004bbed7( 1, 1 );
			break;
		case 0x10015:
			if ( !fn_0046a9f3() )
				fn_004bbed7( 1, 2 );
			else
				fn_004bbed7( -1, 2 );
			break;
		case 0x10016:
			if ( !fn_0046a9f3() )
				fn_004bbed7( 1, 3 );
			else
				fn_004bbed7( -1, 3 );
			break;
		case 0x10018:
			if ( !fn_0046a9f3() )
				(this->*StateMemberInt( fn_004bbda1 ))( 4 );
			else
				(this->*StateMemberInt( fn_004bbda1 ))( 5 );
			break;
		case 0x10017:
			(this->*StateMemberInt( fn_004bbda1 ))( 3 );
			break;
		case 0x10019:
			fn_004bbed7( 0, 0 );
			break;
		case 0x10020:
			(this->*StateMember( fn_004bbb3f ))();
			break;
		case 0x10021:
			(this->*StateMember( fn_004bbb67 ))();
			break;
		case 0x10022:
			(this->*StateMember( fn_004bbb8f ))();
			break;
		case 0x1001a:
			fn_004baf7a( -1 );
			break;
		case 0x1001b:
			fn_004baf7a( 1 );
			break;
		case 0x1001c:
			fn_004bb3b3( -1, 0 );
			break;
		case 0x1001d:
			fn_004bb3b3( 1, 0 );
			break;
		case 0x1001e:
			fn_004bb3b3( 0, -1 );
			break;
		case 0x1001f:
			fn_004bb3b3( 0, 1 );
			break;
		case 0x10023:
			fn_004bc5fc( (int)&msg );
			break;
		case 0x10027:
			fn_004bc67e( (int)&msg );
			break;
		case 0x10024:
			fn_004bc846( (long *)&msg );
			break;
		case 0x10026:
			// MATCH-ONLY: the shared empty body at 0x005d0311, claimed on another class.
			( (nAsyncShipProcedures::tTradeInShip *)this )->fn_005d0311( (const nDataStore::tBuffer *)&msg );
			break;

		// HYPOTHESIS: field_470 is what a click on the map does next; the mouse shows it.
		case 0x1002d:
			if ( field_470 != 1 )
			{
				field_470 = 1;
				g_00898c24->vfunction9( "TransOK" );
			}
			else
			{
				field_470 = 0;
				g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
			}
			break;
		case 0x1002c:
			field_470 = 2;
			g_00898c24->vfunction9( "test" );
			break;
		case 0x1002e:
			field_470 = 3;
			g_00898c24->vfunction9( "test" );
			break;
		case 0x1002f:
			field_470 = 4;
			g_00898c24->vfunction9( "test" );
			break;
		case 0x10029:
			fn_004bc712( (long *)&msg );
			break;

		case 0x10030:
		{
			int camera = 0;
			switch ( msg.m_04 )
			{
			case 0:
				camera = 1;
				break;
			case 1:
				break;
			case 2:
				camera = 2;
				break;
			case 3:
				camera = 3;
				break;
			case 4:
			{
				bool lock = ( (tCameraMgr *)gObject_00918888 )->vfunction11() ^ 1;
				( (tCameraMgr *)gObject_00918888 )->vfunction10( lock );
				fn_004d33a8( 0x10088, lock ? 1 : 0 );
				tString text;
				fn_004cbd87( "CameraLock", lock, text );
				g_0096908c->vfunction8( text.mWideStr(), (long)g_007a12dc );
				continue;
			}
			default:
				continue;
			}
			fn_004d3564( "A3_PREFS", "CameraRadio", g_00850bd8[camera] );
			( (tCameraMgr *)gObject_00918888 )->vfunction8( camera );
			break;
		}

		case 0x10152:
		case 0x10153:
		{
			float factor = 0.0f;
			switch ( msg.id )
			{
			case 0x10152:
				factor = -0.05f;
				break;
			case 0x10153:
				factor = 0.05f;
				break;
			}
			float change = msg.m_04 * factor;
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
			{
				tEntity *target = (tEntity *)g_008e1060.fn_0042496f( player->vfunction12() );
				if ( target )
				{
					tObject_00413a8d_arg *visual = (tObject_00413a8d_arg *)fn_004b94dc( target );
					if ( visual )
					{
						float scale = visual->vfunction15() + change;
						if ( scale > 0.0f )
						{
							visual->vfunction14( scale );
							target->vfunction15( visual->vfunction9() );
						}
					}
				}
			}
			break;
		}

		case 0x1010b:
			if ( !field_480 )
			{
				while ( StateTest( &tGameState::fn_00469e2a )() )
					fn_00469e3e( 0 );
				int mode = gObject_0090b730.fn_0060ca4f();
				if ( mode != 4 && mode != 5 )
					fn_004d32c4( g_00850bb4 );
				else
					fn_004d32c4( g_00850bb8 );
				field_48e = 0;
				if ( field_464 == 0.0 )
				{
					int number = gNetControl.fn_00431c79();
					c_0043127f_node *node = gNetControl.fn_004314f5( number );
					if ( node )
					{
						int32 value = node->field_70;
						gObject_0096ed60.fn_0052c7cc( (int32)0x80000, (int32)( number - 1 ), value,
							(int32)( (fn_0043249c_owner *)&gNetControl )->fn_0043249c( number ), (int32)0, (int32)0,
							0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
					}
					else
						gObject_0096ed60.fn_0052c7cc( (int32)0x80000, (int32)( number - 1 ), (int32)gObject_0092deb4->vfunction33(),
							(int32)1, (int32)0, (int32)0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
				}
				if ( field_464 == 0.0 )
					field_464 = g_00c7c148 + 3000000.0;
			}
			else
			{
				c_0046aa10_message quit;
				quit.id = 0x105;
				fn_0046aa2b( &quit );
			}
			break;

		case 0x1010a:
			if ( !field_480 )
			{
				if ( !gObject_0092deb4->vfunction57() )
				{
					while ( StateTest( &tGameState::fn_00469e2a )() )
						fn_00469e3e( 0 );
				}
				field_48e = 0;
				if ( (gNetControl.*NetControlFlag( fn_00434584 ))() )
				{
					gNetControl.fn_00431821();
					fn_0046aa58();
					return;
				}
				field_480 = 0;
				field_468 = "SelectGame";
				gObject_0090b730.fn_0060ca42( 0 );
				fn_004ad78d();
			}
			else
			{
				c_0046aa10_message quit;
				quit.id = 0x105;
				fn_0046aa2b( &quit );
			}
			break;

		case 0x10109:
			fn_00469e3e( 0 );
			{
				int mode = gObject_0090b730.fn_0060ca4f();
				if ( mode != 4 && mode != 5 )
					fn_004d32c4( g_00850bb4 );
				else
				{
					fn_004d32c4( g_00850bb8 );
					( (tPanelMgr *)fn_00607d61() )->vfunction20();
				}
			}
			field_48e = 0;
			gNetControl.fn_00431821();
			fn_00469e0c( g_00850bbc );
			return;

		case 0x1010c:
		{
			int mode = gObject_0090b730.fn_0060ca4f();
			if ( mode != 4 && mode != 5 )
				fn_004d32c4( g_00850bb4 );
			else
				fn_004d32c4( g_00850bb8 );
			field_48e = 0;
			if ( !gObject_0092deb4->vfunction57() )
				fn_00469e3e( 0 );
			break;
		}

		case 0x100ed:
		case 0x100ee:
		case 0x100ef:
		case 0x100f0:
		{
			tEntity *player = g_008e1060.fn_004249c0( g_008e1060.mGetPlayersControledEntity() );
			if ( player )
				( (tObject_0042496f *)player )->fn_004168ff( field_498[msg.id - 0x100ed] );
			break;
		}
		case 0x100e9:
		case 0x100ea:
		case 0x100eb:
		case 0x100ec:
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
				field_498[msg.id - 0x100e9] = player->vfunction12();
			break;
		}

		case 0x100f1:
		case 0x100f2:
		case 0x100f3:
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			unsigned int index = msg.id - 0x100f1;
			if ( index < gObject_0092deb4->vfunction9() )
			{
				int id = gObject_0092deb4->vfunction13( index );
				tEntity *next = (tEntity *)g_008e1060.fn_0042496f( id );
				if ( !next || next == player )
					return;
				if ( next->vfunction12() == -1 && player )
					next->vfunction13( player->fID );
				g_008e1060.mMarkIDasControledByPlayer( id );
				( (tPhysicalEntity *)player )->fn_004102d9( 0x20000, id, 0, 0, 0 );
			}
			break;
		}

		case 0x100f4:
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
			{
				tBaseWeapon **weapons = (tBaseWeapon **)TACT_SYSTEMS( player )->vfunction58();
				for ( int i = 0; i < 25; i++ )
				{
					if ( weapons[i] )
						weapons[i]->vfunction136( 1 );
				}
			}
			break;
		}
		case 0x100f5:
		case 0x100f6:
		case 0x100f7:
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
			{
				tBaseWeapon **weapons = (tBaseWeapon **)TACT_SYSTEMS( player )->vfunction58();
				for ( int i = 0; i < 25; i++ )
				{
					if ( weapons[i] )
					{
						if ( msg.id != 0x100f5 )
							weapons[i]->vfunction65( (char)( msg.id - 0x100f6 ) );
						else
							weapons[i]->vfunction63();
					}
				}
			}
			break;
		}

		case 0x1004e:
			(this->*StateMember( fn_004bb44b ))();
			break;
		case 0x10061:
			(this->*StateMember( fn_004bb511 ))();
			break;
		case 0x10050:
			fn_004bb497();
			break;
		case 0x10043:
			(this->*StateMember( fn_004bb629 ))();
			break;
		case 0x10040:
			(this->*StateMember( fn_004bb553 ))();
			break;
		case 0x10041:
			(this->*StateMember( fn_004bb5d6 ))();
			break;
		case 0x10042:
			(this->*StateMember( fn_004bb583 ))();
			break;
		case 0x1003f:
			(this->*StateMember( fn_004bb664 ))();
			break;
		case 0x100d7:
			(this->*StateMember( fn_004bb696 ))();
			break;
		case 0x1013a:
			(this->*StateMember( fn_004bb719 ))();
			break;
		case 0x10057:
			(this->*StateMember( fn_004bbab9 ))();
			break;
		case 0x10077:
			(this->*StateMember( fn_004bbbc6 ))();
			break;
		case 0x10146:
			(this->*StateMember( fn_004bbb17 ))();
			break;
		case 0x10137:
			(this->*StateMember( fn_004bb7cb ))();
			break;

		case 0x1012a:
		case 0x1012b:
		case 0x1012c:
			(this->*StateMemberInt( fn_004bb878 ))( msg.id - 0x1012a );
			break;
		case 0x1012d:
		case 0x1012e:
		case 0x1012f:
		case 0x10130:
		case 0x10131:
		case 0x10132:
		case 0x10133:
		case 0x10134:
		case 0x10135:
		case 0x10136:
			(this->*StateMemberInt( fn_004bb8d9 ))( msg.id - 0x1012d );
			break;

		case 0x10154:
			fn_004ab6bc( 0 );
			break;
		case 0x10155:
			fn_004ab6bc( 1 );
			break;
		case 0x10156:
			fn_004ab6bc( 2 );
			break;

		case 0x1010f:
			(this->*StateMemberInt( fn_004bbcc1 ))( 0 );
			break;

		case 0x10025:
		case 0x10126:
		case 0x10127:
		case 0x10128:
			fn_004bc7d7( &msg );
			break;

		case 0x1014c:
			TACT_SHOW_SYSTEM( vfunction85 )
			break;
		case 0x1014d:
			TACT_SHOW_SYSTEM( vfunction101 )
			break;
		case 0x1014e:
			TACT_SHOW_SYSTEM( vfunction76 )
			break;
		case 0x1014f:
			TACT_SHOW_SYSTEM( vfunction88 )
			break;
		case 0x10150:
			TACT_SHOW_SYSTEM( vfunction89 )
			break;

		case 0x10112:
			( (fn_00496330_object *)field_248 )->fn_0049647e();
			break;

		case 0x10157:
			TACT_SEND_VOICE( 0x2e )
			break;
		case 0x10158:
			TACT_SEND_VOICE( 0x2f )
			break;
		case 0x10159:
			TACT_SEND_VOICE( 0x30 )
			break;
		case 0x1015a:
			TACT_SEND_VOICE( 0x31 )
			break;
		case 0x1015b:
			TACT_SEND_VOICE( 0x32 )
			break;
		case 0x1015c:
			TACT_SEND_VOICE( 0x33 )
			break;
		case 0x1015d:
			TACT_SEND_VOICE( 0x34 )
			break;
		case 0x1015e:
			TACT_SEND_VOICE( 0x35 )
			break;
		case 0x1015f:
			TACT_SEND_VOICE( 0x36 )
			break;
		case 0x10160:
			TACT_SEND_VOICE( 0x37 )
			break;
		case 0x10161:
			TACT_SEND_VOICE( 0x38 )
			break;

		case 0x10162:
			( (fn_004b634c_owner *)field_244 )->fn_004b634c( !( (fn_004b6359_owner *)field_244 )->fn_004b6359() );
			if ( ( (fn_004b6359_owner *)field_244 )->fn_004b6359() )
			{
				c_0046aa10_message panelMsg;
				int panel = *(int *)field_244;	// HYPOTHESIS: the message that opened the panel shown
				panelMsg.id = 0x1011c;
				fn_0046aa2b( &panelMsg );
				panelMsg.id = panel;
				fn_0046aa2b( &panelMsg );
			}
			else if ( *(int *)field_244 != 0x1011c )
			{
				c_0046aa10_message panelMsg;
				panelMsg.id = *(int *)field_244;
				fn_0046aa2b( &panelMsg );
			}
			break;

		case 0x10164:
		{
			tEntity *player = g_008e1060.mGetPlayersControledEntity();
			if ( player )
			{
				fn_004572d6_Object *prefs = new fn_004572d6_Object;
				if ( prefs )
				{
					prefs->field_0 = (long)player;
					prefs->fn_00457d23( TACT_SYSTEMS( player )->vfunction4() );
					prefs->fn_004578b1( TACT_SYSTEMS( player )->vfunction4() );
					g_0096908c->vfunction7( "Saving system prefs", (long)g_007a12dc );
					// MATCH-ONLY: the destructor is the shared empty body at 0x005d80e0, claimed as a
					// free function.
					( (fn_005d80e0_Call)::fn_005d80e0 )( prefs );
					delete prefs;
				}
			}
			break;
		}

		default:
			( (fn_004b550b_owner *)field_244 )->fn_004b5776( &msg );
			break;
		}
	}

	if ( field_48c )
	{
		( (fn_004b550b_owner *)field_244 )->fn_004b49d6();
		gObject_0096ed60.fn_0052c3ae();
		if ( gValue_0090b670 == 2 )
		{
			( (fn_004b550b_owner *)field_244 )->fn_004b5513();
			( (fn_004b550b_owner *)field_244 )->fn_004b550b();
		}
	}
	// MATCH-ONLY: the assignment inside the comparison makes VC6 load the time on its own (fcompp).
	double now;
	if ( field_464 != 0.0 && ( now = g_00c7c148 ) > field_464 )
	{
		fn_004ad78d();
		field_464 = 0.0f;
	}
}

// FUNCTION: STARFLEETOP 0x004adc4c
char *tState_Tactical::vfunction13()
{
	return "tactical";
}

// FUNCTION: STARFLEETOP 0x004adc52
unsigned char tState_Tactical::fn_004adc52()
{
	return field_48e;
}

// FUNCTION: STARFLEETOP 0x004adc79
// FUNCTION: STARFLEETOP 0x004adc6d
// FUNCTION: STARFLEETOP 0x004adc63
tState_Tactical g_tState_Tactical;

// HYPOTHESIS: a free accessor for the one tactical state; whether it was a static member is not known.
// FUNCTION: STARFLEETOP 0x004adc83
tState_Tactical *fn_004adc83()
{
	return &g_tState_Tactical;
}

// HYPOTHESIS: an object of unknown type at 0x008515c8; the slot returns only its address.
extern int g_008515c8;

// FUNCTION: STARFLEETOP 0x004af807
void *tState_Tactical::vfunction19()
{
	return &g_008515c8;
}

// FUNCTION: STARFLEETOP 0x004b6647
void tState_Tactical::vfunction10( int param_1 )
{
	g_00919f00.fn_004b6642();
}

// FUNCTION: STARFLEETOP 0x004b714d
void tState_Tactical::vfunction7( int param_1 )
{
	field_240 = 0;
	g_00919f00.fn_004b6642();
}

// FUNCTION: STARFLEETOP 0x004b99f7
void tState_Tactical::vfunction8( int *param_1 )
{
	// HYPOTHESIS: the argument is the view, as in vfunction9.
	tView3D *view = (tView3D *)param_1;
	view->mSetClearColor( 0, 0, 0 );
	view->mClear( true, true );
	gObject_00918888->vfunction3();
	view->mSetCameraMtx( *( (fn_00918888_slots *)gObject_00918888 )->vfunction4() );
}

// FUNCTION: STARFLEETOP 0x004b9a3a
void tState_Tactical::vfunction9( int *param_1 )
{
	char haveTarget;
	tPoint3 target;
	if ( param_1 )
	{
		// HYPOTHESIS: the counts of the seven growable arrays (+4 of each {data, count, capacity}).
		*(int *)&field_410.m_data[4] = 0;
		*(int *)&field_41c.m_data[4] = 0;
		*(int *)&field_428.m_data[4] = 0;
		*(int *)&field_434.m_data[4] = 0;
		*(int *)&field_440.m_data[4] = 0;
		*(int *)&field_44c.m_data[4] = 0;
		*(int *)&field_458.m_data[4] = 0;
		// HYPOTHESIS: the argument is the view (slot 55 returns its matrix, slot 60 its projection).
		tView3D *view = (tView3D *)param_1;
		const tMatrix *matrix = &view->mGetCameraMtx();
		field_294 = *matrix;
		gMatrix_0092f5b8 = *matrix;
		float halfWidth = (float)( ( field_1f0[2] - field_1f0[0] ) >= 0 ? ( field_1f0[2] - field_1f0[0] ) : 0 ) * 0.5f;
		float halfHeight = (float)( ( field_1f0[3] - field_1f0[1] ) >= 0 ? ( field_1f0[3] - field_1f0[1] ) : 0 ) * 0.5f;
		{
			tMatrix screen;
			screen.mTranslate( (float)field_1f0[0] + halfWidth, (float)field_1f0[1] + halfHeight, 0.0f );
			screen.mScale( halfWidth, -halfHeight, 1.0f );
			screen.mMult( view->mGetProjMtx() );


			field_31c = screen;
			screen.mMult( field_2d8, field_294 );
			gMatrix_0092f570 = field_2d8;
			gMatrix_0092f528 = field_31c;
		}
		g_0092f478.fn_004b9d12( (fn_0092f478_object *)field_360 );
		haveTarget = ( (fn_00918888_slots *)gObject_00918888 )->vfunction6( &target );
		int kind = ( (fn_00918888_slots *)gObject_00918888 )->vfunction5();
		( (fn_0092f478_object *)field_360 )->fn_004afec0( &target, kind, &field_294 );
		if ( g_00850bd4 != 0 && !g_b008930a2 )
		{
			fn_00509aaf( (fn_00509aaf_View *)param_1 );
			( (fn_004bc3e1_owner *)&field_1ac )->fn_004bc3e1( param_1 );
			fn_0050a25d( param_1 );
			if ( haveTarget )
			{
				if ( g_b00850b62 && gObject_00918888->vfunction8() != 5 )
					( (fn_004b05f8_owner *)&field_0c )->fn_004b05f8( param_1, &target );
				if ( gObject_00918888->vfunction8() != 5 )
					( (void (*)( fn_00509aaf_View *, tPoint3 ))fn_00509e09 )( (fn_00509aaf_View *)param_1, target );
			}
			( (fn_005d80e0_Call)::fn_005d80e0 )( this );
			fn_004ba05b( param_1 );
			fn_004ba5ea( param_1 );
			// HYPOTHESIS: the settings block the view's slot 32 takes; only these fields are set
			// (the block shares the matrix's stack slot, so it is at least 0x44 bytes).
			struct
			{
				int unused;
				int type;
				float f1;
				float f2;
				float f3;
				float pad[3];
				float f4;
				float f5;
				float f6;
				float f7;
				float tail[5];
			} light;
			light.f4 = 1.0f;
			light.type = 0;
			light.f3 = -1.0f;
			light.f5 = 1.0f;
			light.f6 = 1.0f;
			light.f1 = 0.0f;
			light.f2 = 0.0f;
			light.f7 = ( view->mGetCaps() & 0x20 ) ? 1.5f : 4.0f;
			view->mSetLightDescription( 0, *(const tGLLightDesc *)&light.type );
			view->mEnableLight( 0, true );
			if ( view->mGetMaxNumLights() > 1 )
				view->mEnableLight( 1, false );
			fn_004ba7c7( param_1 );
			fn_004ecfb3( view );
			( (fn_00967af4_slots *)g_00967af4 )->vfunction2( param_1 );
		}
		fn_004ba9eb( param_1 );
	}
}

// FUNCTION: STARFLEETOP 0x004b9dd6
void tState_Tactical::vfunction11( int param_1 )
{
	int *rect = field_1f0;
	if ( rect[0] < rect[2] && rect[1] < rect[3] )
	{
		fn_004b97cc( rect );
		return;
	}
	rect = field_1e0;
	if ( rect[0] < rect[2] && rect[1] < rect[3] )
		fn_004b97cc( rect );
}

}	// namespace tState_Namespace_Tactical
