// Unit:      unsorted/fn_00436945.cpp
// Functions: 0x00436945 to 0x00436a66, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <set>

class tNotifiee;

// MATCH-ONLY: declares 0x00436a53's member in the widely included header.
#define TVALUE_FN_00436A53
#include "unsorted/tValueBase.h"

template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init();

#include "unsorted/fn_004369e7_owner.h"


// FUNCTION: STARFLEETOP 0x00436945
float fn_004369e7_owner::fn_00436945( float param_1, float param_2 )
{
	float current = (float)vfunction10();
	field_38 = current;
	if( current < field_3c )
	{
		field_3c = current;
		fn_004369ef();
		return param_1;
	}
	float amount = param_1;
	if( amount > current )
		amount = current;
	field_3c += amount * param_2;
	fn_004369ef();
	return param_1 - amount;
}

// MATCH-ONLY: the clamp and the subtraction as an inline function, for the pointer to the pool.
inline float fn_inline_drain( float &pool, float amount )
{
	if( amount > pool )
		amount = pool;
	pool -= amount;
	return amount;
}

// FUNCTION: STARFLEETOP 0x004369a3
float fn_004369e7_owner::fn_004369a3( float param_1, float param_2 )
{
	float amount = !m_c0 ? 0.0f : fn_inline_drain( field_3c, param_1 * param_2 );
	fn_004369ef();
	return amount;
}

// FUNCTION: STARFLEETOP 0x004369dc
void fn_004369e7_owner::fn_004369dc()
{
	m_c0 = 1;
}

// FUNCTION: STARFLEETOP 0x004369e7
void fn_004369e7_owner::fn_004369e7()
{
	m_c0 = 0;
}

// MATCH-ONLY: setting the flag through an inline function, for the pointer to it.
inline void fn_inline_set( bool &flag )
{
	flag = true;
}

// FUNCTION: STARFLEETOP 0x004369ef
void fn_004369e7_owner::fn_004369ef()
{
	float current = (float)vfunction10();
	field_38 = current;
	if( !field_c4 )
	{
		field_3c = current;
		fn_inline_set( field_c4 );
	}
	if( current < field_3c )
		field_3c = current;
	field_9c.vfunction3( field_3c );
	field_9c.vfunction4( field_38 );
}

// HYPOTHESIS: the set step of a float value: assign, then notify with (3, 0).
// FUNCTION: STARFLEETOP 0x00436a53
template<> void tValue<float>::fn_00436a53( float value )
{
	m18 = value;
	fn_006712c0( 3, 0 );
}

// The library's tree _Init (<xtree>) for tNotifier's set of tNotifiee pointers.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00436a66
template<> void std::_Tree<tNotifiee *, tNotifiee *, std::set<tNotifiee *>::_Kfn, std::less<tNotifiee *>, std::allocator<tNotifiee *> >::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: never called; the set's constructor makes VC6 emit the specialization above.
void fn_00436a66_user()
{
	std::set<tNotifiee *> notifiees;
}
