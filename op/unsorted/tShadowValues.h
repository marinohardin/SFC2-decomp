//	tShadowValues.h: the shadow classes that follow one value object (a tNotifiee each) and
//	copy it, when it changes, into another value object or into a named interface element:
//	tShadowInt, tShadowFloat, tShadowDragBar, tShadowGaugeStr, tShadowFloatV, tShadowTStr,
//	tShadowIntStr, tShadowFloatStr, tRadioShadow, tShadowMinMaxRadio and tShadowTrans.
// Evidence:  class (RTTI for every class and base; tActualPlayer holds them as members;
//            original file unknown)

#ifndef tShadowValues_h
#define tShadowValues_h 1

#include <string.h>

#include "Tiger/tstring.h"
#include "unsorted/tMinMaxInt.h"
#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"

// Every class here is a tNotifiee with the same three-slot vtable (four for tShadowGaugeStr and
// tShadowMinMaxRadio): slot 0 the notification (vfunction1, below), slot 1 the scalar deleting
// destructor, which all of them share (0x004a0402; the destructors are tNotifiee's and are
// implicit), and slot 2 a setter. The notification is given a code; on 1 or 3 it casts the
// tNotifier it follows (tNotifiee::field_0x4) to the value class it expects and, when the cast
// succeeds, copies the value on. The constructors and slot 2 are inline: tActualPlayer's
// constructor builds most of these members inline, and the copies it calls (0x004a03bc and on)
// are the out-of-line ones VC6 made there. vfunctionN is slot N-1.

// tShadowInt (RTTI, vtable 0x007a0df0, 0xc bytes): a tValue<long> into a tValue<long>.
class tShadowInt : public tNotifiee
{
public:
	tShadowInt() { m08 = 0; }
	virtual void vfunction1( long param_1 );
	// The shared body is 0x004a037a.
	virtual void vfunction3( tValue<long> *param_1 ) { m08 = param_1; }

	tValue<long> *m08;
};

// tShadowFloat (RTTI, vtable 0x007a0e44, 0xc bytes): a tMinMaxFloat into a tMinMaxFloat. The
// constructor's out-of-line copy is 0x004a03bc.
class tShadowFloat : public tNotifiee
{
public:
	tShadowFloat();
	virtual void vfunction1( long param_1 );
	// HYPOTHESIS: slot 2 sets the target; tActualPlayer::vfunction27 passes 0 to it. The
	// shared body is 0x004a037a.
	virtual void vfunction3( tMinMaxFloat *param_1 ) { m08 = param_1; }

	tMinMaxFloat *m08;
};

// FUNCTION: STARFLEETOP 0x004a03bc
inline tShadowFloat::tShadowFloat()
{
	m08 = 0;
}

// tShadowDragBar (RTTI, vtable 0x007a0e34): a tShadowFloat that copies only the value, and only
// on code 3.
class tShadowDragBar : public tShadowFloat
{
public:
	virtual void vfunction1( long param_1 );
};

// tShadowGaugeStr (RTTI, vtable 0x007a0e20, 0x54 bytes): a tShadowFloat that also shows the
// value with one decimal under the name at +0xc (slot 3, 0x004a03f0, appends to the name).
class tShadowGaugeStr : public tShadowFloat
{
public:
	tShadowGaugeStr() { m0c[0] = 0; }
	virtual void vfunction1( long param_1 );
	virtual void vfunction4( const char *param_1 );

	char m0c[0x48];
};

// tShadowFloatV (RTTI, vtable 0x007a0e10, 0xc bytes): a tValue<float> into a tValue<float>.
class tShadowFloatV : public tNotifiee
{
public:
	tShadowFloatV() { m08 = 0; }
	virtual void vfunction1( long param_1 );
	// The shared body is 0x004a037a.
	virtual void vfunction3( tValue<float> *param_1 ) { m08 = param_1; }

	tValue<float> *m08;
};

// tShadowTStr (RTTI, vtable 0x007a0dbc, 0x50 bytes): a tValueI<tString> shown under the name at
// +8 (slot 2, 0x004a03de, appends to the name). The constructor's out-of-line copy is
// 0x004a03cd.
class tShadowTStr : public tNotifiee
{
public:
	tShadowTStr();
	virtual void vfunction1( long param_1 );
	virtual void vfunction3( const char *param_1 );

	char m08[0x48];
};

// FUNCTION: STARFLEETOP 0x004a03cd
inline tShadowTStr::tShadowTStr()
{
	m08[0] = 0;
}

// tShadowIntStr (RTTI, vtable 0x007a0dcc): a tShadowTStr showing a tValue<long>.
class tShadowIntStr : public tShadowTStr
{
public:
	virtual void vfunction1( long param_1 );
};

// tShadowFloatStr (RTTI, vtable 0x007a0e00): a tShadowTStr showing a tValue<float> with two
// decimals.
class tShadowFloatStr : public tShadowTStr
{
public:
	virtual void vfunction1( long param_1 );
};

// tRadioShadow (RTTI, vtable 0x007a0ed8, 0xa0 bytes): two names and an offset (slot 2,
// 0x004a0432, copies at most 0x48 characters of each). Its constructor's out-of-line copy is
// 0x004a041e. Its own slot 0 is the shared empty body (0x00401038).
class tRadioShadow : public tNotifiee
{
public:
	tRadioShadow();
	virtual void vfunction3( const char *param_1, const char *param_2, long param_3 );

	char m08[0x49];
	char m51[0x49];
	long m9c;
};

// FUNCTION: STARFLEETOP 0x004a041e
inline tRadioShadow::tRadioShadow()
{
	m08[0] = 0;
	m51[0] = 0;
}

// FUNCTION: STARFLEETOP 0x004a0432
inline void tRadioShadow::vfunction3( const char *param_1, const char *param_2, long param_3 )
{
	strncpy( m08, param_1, 0x48 );
	strncpy( m51, param_2, 0x48 );
	m9c = param_3;
}

// tShadowMinMaxRadio (RTTI, vtable 0x007a0ddc, 0xa4 bytes): a tRadioShadow that follows a
// tMinMaxInt, copies it into the tMinMaxInt at +0xa0 (slot 3, 0x004a0464) and selects the
// button named by the value plus the offset.
class tShadowMinMaxRadio : public tRadioShadow
{
public:
	tShadowMinMaxRadio() { ma0 = 0; }
	virtual void vfunction1( long param_1 );
	virtual void vfunction4( tMinMaxInt *param_1 );

	tMinMaxInt *ma0;
};

// HYPOTHESIS: the value a tTransporterStat holds, 0x10 bytes: an integer, then three floats that
// tShadowTrans fills from a tMinMaxFloat's value, minimum and maximum. tTransporterStat's
// constructor (0x004a0355) stores -1 and three zeros.
class tTransData
{
public:
	long m00;
	float m04;
	float m08;
	float m0c;
};

// RTTI names tValue<tTransData>. As for tValue<tWeaponStat> (unsorted/tShadowBase.h), slot 1
// takes its T by value: tShadowTrans copies a whole tTransData onto the stack for it.
template <>
class tValue<tTransData> : public tValueBase
{
public:
	virtual void vfunction2( tTransData param_1 );
	// An inline read of the whole value, as tValue<T>'s: tTransporterGauge::vfunction1 (0x004c4b2a)
	// copies all of it to read the integer.
	operator tTransData() const { return m18; }
	// HYPOTHESIS: inline reads of the first two floats, by offset, as tMinMaxFloat's.
	float get_m1c() const { return m18.m04; }
	float get_m20() const { return m18.m08; }

	tTransData m18;
};

// tShadowTrans (RTTI, vtable 0x007a0ee8, 0x1c bytes): a tMinMaxFloat into the tTransData at +8,
// which it then hands to the value object at +0x18 (slot 2, the shared body 0x0043668f). The
// constructor's out-of-line copy is 0x004a0471.
class tShadowTrans : public tNotifiee
{
public:
	tShadowTrans();
	virtual void vfunction1( long param_1 );
	virtual void vfunction3( tValue<tTransData> *param_1 ) { m18 = param_1; }

	// HYPOTHESIS: sets the integer of the tTransData and, when it changed, hands the whole
	// tTransData on.
	void fn_004a6c14( long param_1 );

	tTransData m08;
	tValue<tTransData> *m18;
};

// FUNCTION: STARFLEETOP 0x004a0471
inline tShadowTrans::tShadowTrans()
{
	m18 = 0;
}

typedef char tShadowTrans_size_is_0x1c[ sizeof( tShadowTrans ) == 0x1c ? 1 : -1 ];
typedef char tShadowInt_size_is_0xc[ sizeof( tShadowInt ) == 0xc ? 1 : -1 ];
typedef char tShadowGaugeStr_size_is_0x54[ sizeof( tShadowGaugeStr ) == 0x54 ? 1 : -1 ];
typedef char tShadowTStr_size_is_0x50[ sizeof( tShadowTStr ) == 0x50 ? 1 : -1 ];
typedef char tRadioShadow_size_is_0xa0[ sizeof( tRadioShadow ) == 0xa0 ? 1 : -1 ];

#endif	// tShadowValues_h
