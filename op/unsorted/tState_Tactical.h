//	tState_Tactical.h: tState_Namespace_Tactical::tState_Tactical, the tactical (in-mission) game state.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_Tactical_h
#define tState_Tactical_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tGameState.h"
#include "unsorted/tTacticalSubStateMan.h"
#include "unsorted/tGLSprite.h"
#include "Tiger/tUniFont.h"

class tEntity;
class fn_004b70ac_Surface;
class tGLSurface;
class tView3D;
struct tagRECT;
typedef struct tagRECT RECT;

void __fastcall fn_004afa40( void *self );
void __fastcall fn_004bc256( void *self );
int *__fastcall fn_004230b9( int *p );
void *__fastcall fn_004afa1c( void *self, int, unsigned capacity );
void *__fastcall fn_004afb43( void *self, int, unsigned capacity );
void *__fastcall fn_004afbc4( void *self, int, unsigned capacity );
void *__fastcall fn_004afc63( void *self, int, unsigned capacity );
void *__fastcall fn_004afd4d( void *self );

// HYPOTHESIS: the member type of the seven growable arrays: {data, count, capacity}, whose
// destructor is the function at 0x004afa40. Most likely a template: the four constructors differ
// only in the element size, and the destructor is one body for all of them.
// MATCH-ONLY: the constructors are claimed as free __fastcall functions with a dummy edx argument
// in unsorted/fn_004AF000.cpp, which would load edx here; the original calls them as members with
// one stack argument. So Constructor gives such a function as a member, the owner calls it on the
// array, and the array's own constructor takes the result and does nothing.
class fn_004afa40_Array
{
public:
	typedef fn_004afa40_Array *(fn_004afa40_Array::*tConstructor)( unsigned );
	static tConstructor Constructor( void *(__fastcall *function)( void *, int, unsigned ) )
	{
		union
		{
			void *(__fastcall *function)( void *, int, unsigned );
			tConstructor member;
		} constructor;
		constructor.function = function;
		return constructor.member;
	}
	fn_004afa40_Array( fn_004afa40_Array * ) {}
	~fn_004afa40_Array() { fn_004afa40( this ); }
	// HYPOTHESIS: called only on the object tAIOffensiveOfficer holds at 0xf4, so they may belong
	// to a class derived from this one: the first finds an index and a time, or returns -1; the
	// second steps to the next index and gives the time to add.
	int fn_005249e6( int param_1, int param_2, float *param_3 );
	int fn_00524a9c( float *param_1 );
	unsigned char m_data[0xc];
};

// HYPOTHESIS: the member type of the list head at +0x1ac, whose constructor is 0x004230b9 and
// whose destructor is 0x004bc256.
class fn_004bc256_List
{
public:
	fn_004bc256_List() { fn_004230b9( (int *)this ); }
	~fn_004bc256_List() { fn_004bc256( this ); }
	// HYPOTHESIS: makes a number of random entries within a range; the state's slot 1 passes
	// 500.0 and 1000.
	void fn_004bc282( float range, int count );
	int field_00;    // the number of entries
	tPoint3 *field_04;    // their positions
	struct tGLRgbQuad *field_08;    // their colours
};

// The static object at 0x00919f00, on which slots 7 and 10 call 0x004b6642. Its class is in
// unsorted/fn_00919f00_object.h.
class fn_00919f00_object;

extern fn_00919f00_object g_00919f00;

#include "unsorted/fn_004b7f9e_Rect.h"












// HYPOTHESIS: the 0xb0-byte object built by 0x004afd4d (tState_Tactical's field_360, and the
// global at 0x0092f478 that the three matrices at 0x0092f528 to 0x0092f5b8 follow). The member
// split follows 0x004afd4d's stores and 0x004b9d12's copy, which copies +0x40 and +0x70 as
// four 12-byte elements each.
#if defined( tState_Tactical_0092f478_constructor )
void * __fastcall fn_004afd4d( void *self );
#endif
class fn_0092f478_object
{
public:
// MATCH-ONLY: only the unit that defines the global sees the constructor, whose body is the call.
#if defined( tState_Tactical_0092f478_constructor )
	fn_0092f478_object()	{ fn_004afd4d( this ); }
#endif
	// HYPOTHESIS: a member: 0x004b97cc calls it on field_360 with a field of view, the near and
	// far distances and the view's rectangle.
	void fn_004afdb6( float fov, float nearDistance, float farDistance, const fn_004b7f9e_Rect *rect );
	void fn_004afec0( tPoint3 *point, int kind, tMatrix *matrix );
	// HYPOTHESIS: whether a sphere is in the object's view volume. 0x004ecfb3 calls it with ecx
	// alone set to the global object, so it is a member.
	bool fn_004aff50( const tPoint3 &point, float radius );
	fn_0092f478_object &fn_004b9d12( fn_0092f478_object *other );
	int field_00;
	int field_04;
	int field_08;
	int field_0c;
	float field_10;
	float field_14;
	float field_18;
	float field_1c;
	float field_20;
	float field_24;
	float field_28;
	float field_2c;
	// HYPOTHESIS: a rectangle: 0x004b9d12 copies these four dwords as one plain struct.
	fn_004b7f9e_Rect field_30;
	tPoint3 field_40[4];
	tPoint3 field_70[4];
	float field_a0[4];
};

// HYPOTHESIS: the object at tState_Tactical's field_0c. Its constructor is inlined in the state's
// (0x004aae0f), which shows the first seven members. 0x004b0388 and 0x004b04c0 read the elements
// and their number, which end where the state's field_1ac starts.
class fn_004b05f8_owner
{
public:
	// HYPOTHESIS: the last two points are the corners of a rectangle no line is drawn in, by the
	// two functions' comparisons. The first eight bytes, and so where an element starts, are a
	// guess: sixteen elements then fill the space between field_18 and the number.
	struct tElement
	{
		int field_00;
		int field_04;
		tPoint2 field_08;
		tPoint2 field_10;
	};
	fn_004b05f8_owner()
		: field_00( 30 ),
		field_04( 10.0f ),
		field_08( 10.0f ),
		field_0c( 0.2f, 0.2f, 0.2f ),
		field_18( 1.0f )
	{
	}
	void fn_004b05f8( int *view, tPoint3 *point );
	// HYPOTHESIS: takes a colour, three floats it clamps to 0..1.
	void fn_004b0016( float *rgb );
	void fn_004b0388( tView3D *view, float x0, float x1, float y );
	void fn_004b04c0( tView3D *view, float y0, float y1, float x );
	int field_00;
	float field_04;
	float field_08;
	tPoint3 field_0c;
	float field_18;
	tElement field_1c[16];
	int field_19c;	// the number of elements in use
};

namespace tState_Namespace_Tactical
{

// The state is one static object at 0x00917f10 (constructor 0x004aae0f, destructor 0x004ab015,
// reached through the accessor 0x004adc83). The next global starts at 0x009183c0, which makes
// the size 0x4b0, and the constructor's last store is at 0x4ac. Vtable 0x007a1344: 19 slots.
// Base: tGameState (constructor 0x00469cd7 called first, vtable 0x0079ec4c), 0xc bytes.
// Members are placed by the offsets the constructor and the slot bodies use; a member is typed
// only where a use proves it, the rest is left as bytes under its offset.
// The slots this state does not declare are tGameState's own. Slot names follow the symbol table
// (slot n is vfunction(n+1)); parameter types are the base's.
class tState_Tactical : public tGameState
{
public:
	tState_Tactical();
	virtual ~tState_Tactical();	// 0x004ab015
	virtual bool vfunction2();	// 0x004ab0f1
	virtual void vfunction3();	// 0x004abadd, the per-frame update (6690 bytes)
	virtual bool vfunction4();	// 0x004ab70a
	virtual void vfunction6(int param_1);	// 0x004b66a8
	virtual void vfunction7(int param_1);	// 0x004b714d: clears field_240, then calls 0x004b6642 on 0x00919f00
	virtual void vfunction8(int *param_1);	// 0x004b99f7: calls slots 26 and 29 of its argument
	virtual void vfunction9(int *param_1);	// 0x004b9a3a: copies the argument's matrix (slot 55) into field_294
	virtual void vfunction10(int param_1);	// 0x004b6647
	virtual void vfunction11(int param_1);	// 0x004b9dd6
	virtual char *vfunction13();	// 0x004adc4c: returns the state's name
	virtual void vfunction15(c_0046aa10_message *param_1);	// 0x004b2f8b
	virtual void vfunction17(int *param_1);	// 0x004b3809
	virtual void *vfunction19();	// 0x004af807: returns a constant address

	// HYPOTHESIS: 0x004b35db keeps ecx live up to its call of 0x004bc55a, which it makes
	// without loading ecx: both are members of one class, and the class is only a guess.
	void fn_004b35db(long *event);
	void fn_004b362e(long *event);
	void fn_004b3758(long *event);
	void fn_004b3793(long *event);
	void fn_004b37ce(long *event);
	bool fn_004bc55a(long x, long y, char *out);
	// HYPOTHESIS: the analysis named 0x004bc5fc for the message it builds; its offsets are this
	// class's. The argument is not read.
	void fn_004bc5fc(int param_1);
	// HYPOTHESIS: a member, as it calls 0x004ad89d and 0x004ad878 on this. The argument is not read.
	void fn_004bc67e(int param_1);
	// HYPOTHESIS: a member, as it calls 0x004bc55a without loading ecx; the argument is the event
	// 0x004bc846 takes.
	void fn_004bc712(long *event);
	void fn_004bc846(long *event);
	void fn_004ba05b(int *param_1);
	// HYPOTHESIS: a member; it does not read this.
	void fn_004ba357(tView3D *view, tPoint3 point, float radius);
	void fn_004ba5ea(int *param_1);
	void fn_004ba7c7(int *param_1);
	void fn_004ba9eb(int *param_1);
	unsigned char fn_004adc52();
	void fn_004aba4f();
	// HYPOTHESIS: members, as slot 1 (0x004ab0f1) loads this before calling them.
	void fn_004af80d();
	void fn_004bc7d7(c_0046aa10_message *msg);
	void fn_004ad814( int param_1 );	// 0x004b54e2 passes its field_4ac
	int *fn_004ad878();
	int *fn_004ad89d();
	void fn_004ad8c2();
	void fn_004ada57();
	// HYPOTHESIS: members, as slot 5 (0x004b66a8) loads this before calling them; the first
	// argument is the surface that slot is given, the second one a setting it reads.
	void fn_004b69d7(tGLSurface *surface);
	void fn_004b723e(tGLSurface *surface);
	void fn_004b7430(tGLSurface *surface);
#ifdef TSTATE_TACTICAL_FN_004B7509	// MATCH-ONLY: set by unsorted/fn_004B7000.cpp alone, as this header is widely included
	fn_004b7509_Entry *fn_004b7509(tGLSurface *surface, tEntity *entity, fn_004b7509_Entry *entry, tPoint3 point, tEntity *own, int detail);
#endif
	void fn_004b8115(tGLSurface *surface, int param_2);
	void fn_004b85f1(tGLSurface *surface);
	void fn_004b94e3(tGLSurface *surface, int param_2);
	void fn_004b7161(const char *text, RECT *rect);
	void fn_004b71af(int *rect);
	bool fn_004b97cc(int *rect);
	void fn_004b9e11(tEntity *entity);
	tEntity *fn_004b720d();
	void fn_004b723e(fn_004b70ac_Surface *surface);
	// Slot 2 (0x004abadd) calls it on this with -1.
	void fn_004baef4(float speed);
	// HYPOTHESIS: a member, as it keeps ecx for its calls of 0x005d80e0. The argument's sign
	// says which way the game speed goes.
	void fn_004baf7a(int direction);
	// HYPOTHESIS: the shared empty body (one ret); 0x004baf7a calls it with this in ecx.
	void fn_005d80e0();
	// HYPOTHESIS: a member, as it keeps ecx for its call of 0x005d80e0. The signs of the two
	// arguments step the turning and the firing speed by a tenth.
	void fn_004bb3b3(int turning, int firing);
	// HYPOTHESIS: the class, from its use of the float at +0x494 of this.
	void fn_004bb497();
	// HYPOTHESIS: selects the player's next (aDirection above zero) or previous target of a kind:
	// 0 anything, 1 any ship, 2 a ship with the relation 1 to 3, 3 one with the relation 5 or 6.
	void fn_004bbed7(int aDirection, int aKind);
	// HYPOTHESIS: 0x004bbed7 calls it on its own object.
	void fn_004bc197();

	fn_004b05f8_owner field_0c;
	// 3 dwords zeroed by 0x004230b9, released by 0x004bc256 (a list head).
	fn_004bc256_List field_1ac;
	unsigned char field_1b8[0x1e0 - 0x1b8];
	// Two screen rectangles (left, top, right, bottom): the slots compare a point against them.
	int field_1e0[4];
	int field_1f0[4];
	unsigned char field_200[0x240 - 0x200];
	unsigned char field_240;
	unsigned char field_241[3];
	int field_244;
	int field_248;
	// The point 0x004bc5fc steers the player's ship towards.
	tPoint3 field_24c;
	unsigned char field_258;
	unsigned char field_259[3];
	int field_25c[4];
	unsigned char field_26c[8];
	int field_274;	// -1
	int field_278[4];
	unsigned char field_288[8];
	int field_290;	// -1
	// Three matrices, identity at construction, the flag at +0x41 set to 1 on all three.
	tMatrix field_294;
	tMatrix field_2d8;
	tMatrix field_31c;
	// 0xb0 bytes built by 0x004afd4d: floats from +0x10 to +0x2c, 4 dwords at +0x30, three
	// blocks cleared by memset at +0x40 (0x30), +0x70 (0x30) and +0xa0 (0x10).
	unsigned char field_360[0xb0];
	// Seven growable arrays, each {data, count, capacity}, started with room for 40 and freed by
	// 0x004afa40. Element sizes from the allocating constructors: 0x1c at +0x410 and +0x41c
	// (0x004afa1c), 4 at +0x428, +0x434 and +0x458 (0x004afb43), 8 at +0x440 (0x004afc63),
	// 0x14 at +0x44c (0x004afbc4).
	fn_004afa40_Array field_410;
	fn_004afa40_Array field_41c;
	fn_004afa40_Array field_428;
	fn_004afa40_Array field_434;
	fn_004afa40_Array field_440;
	fn_004afa40_Array field_44c;
	fn_004afa40_Array field_458;
	float field_464;
	// HYPOTHESIS: names of states (strings), as 0x004aba4f stores them.
	const char *field_468;
	const char *field_46c;
	int field_470;
	unsigned char field_474;
	unsigned char field_475[3];
	// A tTacticalSubStateMan (constructor 0x004bc911): vtable pointer and one pointer, 8 bytes.
	tTacticalSubStateMan field_478;
	unsigned char field_480;
	unsigned char field_481[3];
	int field_484;
	int field_488;
	unsigned char field_48c;
	unsigned char field_48d;
	unsigned char field_48e;
	unsigned char field_48f;
	float field_490;
	float field_494;
	int field_498[4];	// -1
	int field_4a8;
	int field_4ac;
};

typedef char tState_Tactical_size_is_0x4b0[ sizeof( tState_Tactical ) == 0x4b0 ? 1 : -1 ];

// A camera (RTTI); the base of the five camera kinds. Destructor 0x004af2cd, which only stores
// the vtable. Only the vtable pointer is the base's: the kinds use +4 differently (a float in
// tCamera_CenteredShip, an int mode in tCamera_TopDownAutoZoom).
// The vtable 0x007a13fc has six slots: slots 1 and 2 are _purecall, slots 3 to 5 the shared
// 0x00401038 (ret 4: empty, one argument). HYPOTHESIS: the argument types are the ones every
// kind's override reads (slot 2 a 4-byte value of unknown type, slots 3 to 5 a float).
class tCamera
{
public:
	virtual ~tCamera();
	virtual void vfunction2() = 0;					// slot 1
	virtual void vfunction3( int arg1 ) = 0;		// slot 2
	virtual void vfunction4( float arg1 ) {}		// slot 3
	virtual void vfunction5( float arg1 ) {}		// slot 4
	virtual void vfunction6( float arg1 ) {}		// slot 5
};
typedef char tCamera_size_is_0x4[ sizeof( tCamera ) == 0x4 ? 1 : -1 ];

inline tCamera::~tCamera()
{
}

// The base of tCameraMgrEx (RTTI). Destructor 0x004af1bc.
// It has no members: tCameraMgrEx's constructor (0x004aefd4) stores this class's vtable before it
// builds the object at +4.
// The vtable 0x007a13b4 has seventeen slots, 1 to 16 _purecall. HYPOTHESIS: the signatures are
// the ones tCameraMgrEx's overrides show (vtable 0x007a144c).
class tCameraMgr
{
public:
	virtual ~tCameraMgr();
	virtual void vfunction2( int arg1 ) = 0;				// slot 1
	virtual void vfunction3( int arg1, int arg2 ) = 0;		// slot 2
	virtual void vfunction4() = 0;							// slot 3
	virtual int vfunction5() = 0;							// slot 4
	virtual int vfunction6() = 0;							// slot 5
	virtual bool vfunction7( tPoint3 *arg1 ) = 0;			// slot 6
	virtual void vfunction8( int arg1 ) = 0;				// slot 7
	virtual int vfunction9() = 0;							// slot 8
	virtual void vfunction10( bool arg1 ) = 0;				// slot 9
	virtual bool vfunction11() = 0;							// slot 10
	virtual void vfunction12( int arg1 ) = 0;				// slot 11
	virtual void vfunction13( int arg1 ) = 0;				// slot 12
	virtual void vfunction14( int arg1 ) = 0;				// slot 13
	virtual void vfunction15( int arg1 ) = 0;				// slot 14
	virtual int vfunction16() = 0;							// slot 15
	virtual void vfunction17( float arg1 ) = 0;				// slot 16
};
typedef char tCameraMgr_size_is_0x4[ sizeof( tCameraMgr ) == 0x4 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x004af1bc
inline tCameraMgr::~tCameraMgr()
{
}

// The five camera kinds (RTTI). Each derives from tCamera: the destructor 0x004add41 leaves
// tCamera's vtable in every camera member, which needs a derived destructor inlined before it.
// HYPOTHESIS: all but tCamera_TopDownOrthographic derive from tCamera directly.
// All five share the deleting destructor 0x004af2b1; each overrides the slots its vtable fills.
class tCamera_CenteredShip : public tCamera
{
public:
	tCamera_CenteredShip();
	virtual ~tCamera_CenteredShip();
	virtual void vfunction2();						// 0x004af27f
	virtual void vfunction3( int arg1 );			// 0x004adeb9
	virtual void vfunction4( float arg1 );			// 0x004adfa8
	virtual void vfunction5( float arg1 );			// 0x004adfb5
	virtual void vfunction6( float arg1 );			// 0x004ae014
	// HYPOTHESIS: a float: slot 3 (0x004adfa8) adds its argument to it.
	float field_04;
	// HYPOTHESIS: two floats: the constructor (0x004af245) stores them.
	float field_08;
	float field_0c;
};
// tCameraMgrEx holds it at +0x50 and the next camera at +0x60.
typedef char tCamera_CenteredShip_size_is_0x10[ sizeof( tCamera_CenteredShip ) == 0x10 ? 1 : -1 ];

inline tCamera_CenteredShip::~tCamera_CenteredShip()
{
}

class tCamera_TopDownAutoZoom : public tCamera
{
public:
	tCamera_TopDownAutoZoom() { vfunction2(); }
	virtual ~tCamera_TopDownAutoZoom();
	// MATCH-ONLY: throw(), for tCameraMgrEx's constructor (0x004aefd4), which stores no unwind state
	// around this call: the original's compiler had seen the body, which is in another unit here.
	virtual void vfunction2() throw();				// 0x004ae067
	virtual void vfunction3( int arg1 );			// 0x004ae097
	virtual void vfunction4( float arg1 );			// 0x004ae387
	virtual void vfunction6( float arg1 );			// 0x004ae39a
	// The members, from slot 1 (0x004ae067, which resets them all), slot 2 (0x004ae097), slot 3
	// (0x004ae387) and slot 5 (0x004ae39a).
	// HYPOTHESIS: a mode, 0 to 3: slot 1 clears it, slot 2 sets 2 or 3 and steps to 0 or 1.
	int field_04;
	// HYPOTHESIS: the time the mode was set: slot 2 stores the clock (0x00c7c150) as a float.
	float field_08;
	// HYPOTHESIS: an id; slot 1 sets -1 and slot 2 compares it to a ship's +0x1c.
	int field_0c;
	// HYPOTHESIS: an angle: slot 3 adds its argument when field_28 is set; slot 2 takes its sine
	// and cosine.
	float field_10;
	// HYPOTHESIS: the zoom: slot 1 sets 100.0, slot 5 scales and clamps it to 10.0 .. 8050.0.
	float field_14;
	// HYPOTHESIS: a flag: when set, slot 5 keeps the zoom at least field_1c.
	bool field_18;
	unsigned char field_19[3];
	float field_1c;
	// HYPOTHESIS: slot 2 copies field_24 into field_20; slot 1 clears both.
	float field_20;
	float field_24;
	// HYPOTHESIS: a flag: slot 3 turns only while it is set.
	bool field_28;
	unsigned char field_29[3];
};
// tCameraMgrEx holds it at +0x60 and the next camera at +0x8c.
typedef char tCamera_TopDownAutoZoom_size_is_0x2c[ sizeof( tCamera_TopDownAutoZoom ) == 0x2c ? 1 : -1 ];

inline tCamera_TopDownAutoZoom::~tCamera_TopDownAutoZoom()
{
}

class tCamera_OverTheShoulder : public tCamera
{
public:
	tCamera_OverTheShoulder() { vfunction2(); }
	virtual ~tCamera_OverTheShoulder();
	// MATCH-ONLY: throw(), as tCamera_TopDownAutoZoom's.
	virtual void vfunction2() throw();				// 0x004ae577
	virtual void vfunction3( int arg1 );			// 0x004ae5ae
	virtual void vfunction5( float arg1 );			// 0x004aeaf5
	virtual void vfunction6( float arg1 );			// 0x004aeb67
	// The members slot 1 (0x004ae577) resets. HYPOTHESIS: the types follow its stores; field_04
	// and field_30 are integers, field_38 a flag.
	int field_04;
	float field_08;
	int field_0c;
	float field_10;
	float field_14;
	tPoint3 field_18, field_24;	// HYPOTHESIS: the view direction, and the one slot 2 blends from
	int field_30;
	float field_34;
	bool field_38;
	unsigned char field_39[3];
};
// tCameraMgrEx holds it at +0x8c and the next camera at +0xc8.
typedef char tCamera_OverTheShoulder_size_is_0x3c[ sizeof( tCamera_OverTheShoulder ) == 0x3c ? 1 : -1 ];

inline tCamera_OverTheShoulder::~tCamera_OverTheShoulder()
{
}

class tCamera_ReverseOverTheShoulder : public tCamera
{
public:
	tCamera_ReverseOverTheShoulder() { vfunction2(); }
	virtual ~tCamera_ReverseOverTheShoulder();
	// MATCH-ONLY: throw(), as tCamera_TopDownAutoZoom's.
	virtual void vfunction2() throw();				// 0x004aebc0
	virtual void vfunction3( int arg1 );			// 0x004aebea
	virtual void vfunction5( float arg1 );			// 0x004aef09
	virtual void vfunction6( float arg1 );			// 0x004aef7b
	// The members slot 1 (0x004aebc0) resets. HYPOTHESIS: the types follow its stores.
	// tCameraMgrEx holds the object at +0xf4 and a matrix at +0x10c.
	float field_04;
	float field_08;
	int field_0c;
	float field_10;
	bool field_14;
	unsigned char field_15[3];
};
typedef char tCamera_ReverseOverTheShoulder_size_is_0x18[ sizeof( tCamera_ReverseOverTheShoulder ) == 0x18 ? 1 : -1 ];

inline tCamera_ReverseOverTheShoulder::~tCamera_ReverseOverTheShoulder()
{
}

// It derives from tCamera_TopDownAutoZoom: tCameraMgrEx's constructor (0x004aefd4) stores that
// kind's vtable, resets the object, then stores this one's (0x007a14b0), whose functions are the same.
class tCamera_TopDownOrthographic : public tCamera_TopDownAutoZoom
{
public:
	virtual ~tCamera_TopDownOrthographic();
};
// tCameraMgrEx holds it at +0xc8 and the next camera at +0xf4.
typedef char tCamera_TopDownOrthographic_size_is_0x2c[ sizeof( tCamera_TopDownOrthographic ) == 0x2c ? 1 : -1 ];

// The one deleting destructor the five camera kinds share; it calls their folded destructor at
// 0x004af2cd.
// MATCH-ONLY: the empty definition stands for the class's implicit destructor, folded there with
// the other kinds'.
// FUNCTION: STARFLEETOP 0x004af2b1
// FUNCTION: STARFLEETOP 0x004af2cd
inline tCamera_TopDownOrthographic::~tCamera_TopDownOrthographic()
{
}

// HYPOTHESIS: the class of the camera manager's member at +0x16c; its name, layout and argument
// type are not recovered. Slot 11 (0x004af6d0) calls 0x004adde5 on it. Slot 7 (0x004af64f)
// resets the listed members inline; the reset's name is this project's own.
class fn_004adde5_Object
{
public:
	fn_004adde5_Object();	// 0x004addaf
	void fn_004adde5( int arg1 );
	void Reset();
	float field_00;
	float field_04;
	float field_08;
	float field_0c;
	float field_10;
	int field_14;
	int field_18;
	bool field_1c;
	unsigned char field_1d[0x20 - 0x1d];
};

inline void fn_004adde5_Object::Reset()
{
	field_00 = 0.0f;
	field_14 = 0;
	field_18 = 0;
	field_04 = 0.0f;
	field_1c = false;
}

// HYPOTHESIS: the class of 0x004af1c3 is not named by the exe or the SDK; it holds two points at
// +0 and +0xc, and 0x004af1f4, called on it after they are set, is another of its members. Its
// size is its room in tCameraMgrEx, +0x04 to +0x2c. By the values it is given it is a plane.
class fn_004af1c3_Object
{
public:
	fn_004af1c3_Object( const tPoint3 &arg1, const tPoint3 &arg2 ) { fn_004af1c3( arg1, arg2 ); }
	fn_004af1c3_Object( const fn_004af1c3_Object &other ) { fn_004af5d5( other ); }
	void fn_004af1c3( const tPoint3 &arg1, const tPoint3 &arg2 );
	void fn_004af1f4();
	// HYPOTHESIS: copies the argument into this object, and returns this (eax at 0x004af5d5).
	fn_004af1c3_Object *fn_004af5d5( const fn_004af1c3_Object &other );
	// HYPOTHESIS: the point where a line (direction, origin) meets the plane, and whether it does.
	bool fn_004af55f( const tPoint3 &direction, const tPoint3 &origin, tPoint3 &out );
	tPoint3 field_00;
	tPoint3 field_0c;
	// HYPOTHESIS: the plane's distance term, and the three terms of z = a*x + b*y + c (0x004af1f4).
	float field_18;
	float field_1c;
	float field_20;
	float field_24;
};
typedef char fn_004af1c3_Object_size_is_0x28[ sizeof( fn_004af1c3_Object ) == 0x28 ? 1 : -1 ];

// The camera manager (RTTI). Constructor 0x004aefd4, deleting destructor 0x004af2d4; one static
// object at 0x00918890. Its destructor 0x004add41 resets five cameras at +0x50, +0x60, +0x8c,
// +0xc8 and +0xf4; the vtables the constructor stores say which kind sits at which offset.
class tCameraMgrEx : public tCameraMgr
{
public:
	tCameraMgrEx();
	virtual ~tCameraMgrEx();
	virtual void vfunction2( int arg1 );			// 0x004af2f0
	virtual void vfunction3( int arg1, int arg2 );	// 0x004af35b
	virtual void vfunction4();						// 0x004af384
	virtual int vfunction5();						// 0x004af618
	virtual int vfunction6();						// 0x004af61f
	virtual bool vfunction7( tPoint3 *arg1 );		// 0x004af626
	virtual void vfunction8( int arg1 );			// 0x004af64f
	virtual int vfunction9() { return field_48; }	// 0x00547a1c, shared with other classes
	virtual void vfunction10( bool arg1 );			// 0x004af6b8
	virtual bool vfunction11();						// 0x004af6c9
	virtual void vfunction12( int arg1 );			// 0x004af6d0
	virtual void vfunction13( int arg1 );			// 0x004af6e2
	virtual void vfunction14( int arg1 );			// 0x004af6f4
	virtual void vfunction15( int arg1 );			// 0x004af347
	virtual int vfunction16();						// 0x004af354
	virtual void vfunction17( float arg1 );			// 0x00548167, shared with other classes
	// The plane of height field_4c that slot 3 (0x004af384) meets with the line of sight.
	fn_004af1c3_Object field_04;
	// HYPOTHESIS: the active camera: slot 7 (0x004af64f) copies it from field_30.
	tCamera *field_2c;
	// HYPOTHESIS: the cameras: slot 1 (0x004af2f0) calls slot 1 of each non-null one.
	tCamera *field_30[6];
	// HYPOTHESIS: the index of the active camera (0x004af64f).
	int field_48;
	float field_4c;
	tCamera_CenteredShip field_50;
	tCamera_TopDownAutoZoom field_60;
	tCamera_OverTheShoulder field_8c;
	tCamera_TopDownOrthographic field_c8;
	tCamera_ReverseOverTheShoulder field_f4;
	// The matrix the active camera fills (slot 3, 0x004af384), and the origin taken back through it.
	tMatrix field_10c;
	tPoint3 field_150;
	// HYPOTHESIS: a point and a flag, known only from slot 6 (0x004af626), which returns both.
	tPoint3 field_15c;
	bool field_168;
	unsigned char field_169[0x16c - 0x169];
	fn_004adde5_Object field_16c;
	// HYPOTHESIS: a second object of the same class, known only from slot 12 (0x004af6e2).
	fn_004adde5_Object field_18c;
	// HYPOTHESIS: a third object of the same class, known only from slot 13 (0x004af6f4).
	fn_004adde5_Object field_1ac;
	// HYPOTHESIS: a flag, known only from slot 9 (0x004af6b8), which stores it.
	bool field_1cc;
	unsigned char field_1cd[0x1d0 - 0x1cd];
	// HYPOTHESIS: two floats, known only from slot 2 (0x004af35b), which stores both.
	float field_1d0;
	float field_1d4;
	// HYPOTHESIS: the entity the camera follows and its target: tCamera_TopDownAutoZoom's slot 2
	// (0x004ae097) reads the position of both and the target's id and radius.
	tEntity *field_1d8;
	tEntity *field_1dc;
	// HYPOTHESIS: two ints, known only from slot 1 (0x004af2f0), which resets them.
	int field_1e0;
	int field_1e4;
	// HYPOTHESIS: a 4-byte value of unknown type: slot 14 (0x004af347) stores its argument here.
	int field_1e8;
};
// HYPOTHESIS: the declared layout ends with the last member a slot uses; the size is not confirmed.
typedef char tCameraMgrEx_size_is_0x1ec[ sizeof( tCameraMgrEx ) == 0x1ec ? 1 : -1 ];

}	// namespace tState_Namespace_Tactical

void __fastcall fn_004c5b95( void *self );

// HYPOTHESIS: the type of the object at 0x00919b44, whose destructor is the function at 0x004c5b95.
// 0x004c5d2e, called on it with a binding id, gives that binding's text or null.
class fn_004c5b95_Object
{
public:
	~fn_004c5b95_Object() { fn_004c5b95( this ); }
	const char *fn_004c5d2e( long id, long param_2 );
	unsigned char m_data[4];
};

extern fn_004c5b95_Object *g_00919b44;

#include "unsorted/fn_00898c24_object.h"

// HYPOTHESIS: 0x004b4018 shows or hides an interface panel by name; 0x004a634c and 0x004a6670
// take panel names too.
void fn_004b4018( const char *name, bool show );
void fn_004a634c( const char *name );
void fn_004a6670( const char *name, const char *empty );

#endif	// tState_Tactical_h
