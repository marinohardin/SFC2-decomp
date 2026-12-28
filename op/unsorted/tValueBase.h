//	tValueBase.h: tNotifier and tValueBase, the bases of the value objects (tValue<T>).
// Evidence:  class (RTTI; original file unknown)

#ifndef tValueBase_h
#define tValueBase_h 1

#include <set>

class tNotifiee;

// 0x18 bytes: the vtable and the set of tNotifiee objects told about changes. The constructor's
// out-of-line copy (0x004365cd) builds the set at +0x4 (the tree's _Init is 0x00436a66); the
// destructor (0x006711c0) walks it and clears each member's +0x4, the tNotifier it follows.
// Both constructors here are inline in the original: tBatterySystem's (0x004364b6) expands
// tValueBase's and calls tNotifier's, tShadowTarget's (0x004a943b) expands both for two members
// and only tValueBase's for a third. Declared inline here, VC6 makes other choices in some of
// those units (tBatterySystem's would call tValueBase's), so they are declared out of line and a
// unit that needs them inline defines them so (MATCH-ONLY).
class tNotifier
{
public:
	// body at 0x004365cd
	tNotifier();
	virtual ~tNotifier();

	// HYPOTHESIS: called with (3, 0) right after a value object's value is set; a notify step.
	void fn_006712c0( long arg1, long arg2 );
	// HYPOTHESIS: drop a tNotifiee (tNotifiee::fn_004a0384, fn_004a68e2) and add one
	// (fn_004a68e2).
	void fn_00671410( tNotifiee *aNotifiee );
	void fn_00671300( tNotifiee *aNotifiee );
	// HYPOTHESIS: a member of tNotifier, next to the ones above: tGameSpeedBar's destructor
	// (0x004c0d44) calls it, with no argument, on its tValue<long> and on a tMinMaxFloat global
	// before unregistering the name (0x004d35bf).
	void fn_00671520();

	std::set<tNotifiee *> m04;
};

typedef char tNotifier_size_is_0x18[ sizeof( tNotifier ) == 0x18 ? 1 : -1 ];

// The destructor is inline: the exe's copy at 0x004a719c only stores the vtable (0x00799570)
// and jumps to tNotifier's, and the derived classes' destructors repeat those two steps.
class tValueBase : public tNotifier
{
public:
	// body at 0x00436633
	tValueBase();
#ifdef TVALUEBASE_CLAIMED_DESTRUCTOR	// MATCH-ONLY: the unit of the copy at 0x00687470
	virtual ~tValueBase();
#else
	virtual ~tValueBase() {}
#endif
};

#ifdef TVALUEBASE_CLAIMED_DESTRUCTOR
// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x00687470
inline tValueBase::~tValueBase() {}
#endif

// RTTI names tValue<long> (vtable 0x0079955c) and tValue<float> (0x0079bc18); both share
// slot 1 (0x00436a53). The value sits at +0x18.
template <class T>
class tValue : public tValueBase
{
public:
	// HYPOTHESIS: takes one integer; 0x0043e642 passes an int member to it on a tMinMaxFloat.
	virtual void vfunction2( long param_1 );
	// HYPOTHESIS: the set step, as tValueI<tString>'s: assign, then notify with (3, 0).
	tValue &operator=( const T &value ) { m18 = value; fn_006712c0( 3, 0 ); return *this; }
	// HYPOTHESIS: an inline read of the value; 0x00444654 loads two values and compares them
	// with fcompp, the shape of two inline calls.
	operator T() const { return m18; }

#ifdef TVALUE_FN_00436A53
	void fn_00436a53( T value );	// MATCH-ONLY: only unsorted/fn_00436945.cpp declares it
#endif

	T m18;
};

// HYPOTHESIS: slot 1 of the value object takes a float in the gauges' vfunction42; 0x0043e642
// passes an int to the same slot, so this view gives it a float.
class fn_004c45e5_value
{
public:
	virtual void vfunction1();
	virtual void vfunction2( float param_1 );	// slot 1
};

// RTTI: tMinMaxFloat : tValue<float> (vtable 0x00799578).
class tMinMaxFloat : public tValue<float>
{
public:
	// body at 0x00436612
	tMinMaxFloat();
	// HYPOTHESIS: slots 2 to 4 each take one float (tBatterySystem's constructor passes
	// 0, 0 and the capacity); probably the minimum, the value and the maximum.
	virtual void vfunction3( float param_1 );
	virtual void vfunction4( float param_1 );
	virtual void vfunction5( float param_1 );
	// HYPOTHESIS: two floats; tAmbientLightBar's constructor (0x004c0a47) passes two constants.
	virtual void vfunction6( float param_1, float param_2 );
	virtual void vfunction7( float param_1 );
	// HYPOTHESIS: inline reads of the two other floats, by offset; tShadowTrans::vfunction1
	// (0x004a6c3e) copies all three through the FPU, the shape of inline calls returning a
	// float, where a plain member copy is a mov.
	float get_m1c() const { return m1c; }
	float get_m20() const { return m20; }

	float m1c;
	float m20;
};

#endif	// tValueBase_h
