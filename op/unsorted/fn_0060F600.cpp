// Unit:      unsorted/fn_0060F600.cpp
// Functions: 0x0060f600 to 0x0060ff40, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   sdk-release (harness/units.json)

class c_tNetControl_8D00;

extern c_tNetControl_8D00 *g_00c3b628;

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/Integer.h"
#include <string.h>

// FUNCTION: STARFLEETOP 0x0060f640
fn_0060f640_str::fn_0060f640_str( const char * s )
{
	m04 = 0;
	m08 = 0;
	fn_0060f810( s );
}

// MATCH-ONLY: the original assigns through 0x0060f790, which the casts name.
// FUNCTION: STARFLEETOP 0x0060f670
fn_0060f640_str::fn_0060f640_str( const fn_0060f640_str & other )
{
	m04 = 0;
	m08 = 0;
	*(CryptoPP::Integer*)this = *(const CryptoPP::Integer*)&other;
}

// The deleting destructor 0x0060f620 is not claimed: no symbol or name in the evidence says what
// it is.
// FUNCTION: STARFLEETOP 0x0060f6a0
fn_0060f640_str::~fn_0060f640_str()
{
	if ( m04 )
	{
		::operator delete( m04 );
		m04 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0060f6f0
bool fn_0060f640_str::fn_0060f6f0( const fn_0060f640_str & other ) const
{
	if ( m04 && other.m04 )
		return strcmp( m04, other.m04 ) == 0;
	if ( !m08 && !other.m08 )
		return true;
	return false;
}

// HYPOTHESIS: 0x0060f790 is this class's assignment; it is named for Integer's (library lead).
// FUNCTION: STARFLEETOP 0x0060f790
CryptoPP::Integer &CryptoPP::Integer::operator=( const Integer &t )
{
	if ( this == &t )
		return *this;
	fn_0060f640_str *self = (fn_0060f640_str *)this;
	const fn_0060f640_str &other = *(const fn_0060f640_str *)&t;
	if ( self->m04 )
	{
		::operator delete( self->m04 );
		self->m04 = 0;
	}
	int length = other.m08;
	if ( !length )
	{
		self->m04 = 0;
		self->m08 = 0;
	}
	else
	{
		self->m04 = new char[length + 1];
		self->m08 = length;
		if ( self->m04 )
			memcpy( self->m04, other.m04, length + 1 );
	}
	return *this;
}

// HYPOTHESIS: the same instructions, but the original places the empty-string block before the
// copying one and this build places it after.
// FUNCTION: STARFLEETOP 0x0060f810
fn_0060f640_str &fn_0060f640_str::fn_0060f810( const char * s )
{
	if ( m04 )
	{
		::operator delete( m04 );
		m04 = 0;
	}
	int length;
	if ( s && ( length = strlen( s ) ) != 0 )
	{
		m04 = new char[length + 1];
		m08 = length;
		memcpy( m04, s, length + 1 );
	}
	else
	{
		m04 = 0;
		m08 = 0;
	}
	return *this;
}

// HYPOTHESIS: the parameter is unused; its type follows the caller in tNetControl.cpp.
// FUNCTION: STARFLEETOP 0x0060f880
c_tNetControl_8D00 *fn_0060f880( int n )
{
	return g_00c3b628;
}

// HYPOTHESIS: a global at 0x00c3b478 of an unnamed class; its constructor 0x0060f950 and destructor 0x00610000 are out of line.
class fn_0060f950_Object
{
public:
	fn_0060f950_Object();
	~fn_0060f950_Object();
	fn_0060f950_Object* fn_0060fce0( unsigned char flags );
};
// FUNCTION: STARFLEETOP 0x0060f8e0
// FUNCTION: STARFLEETOP 0x0060f8d0
fn_0060f950_Object g_00c3b478;

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: a global at 0x00c3b468 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x0060f910
fn_0060f640_str g_00c3b468 = "";

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"

#include "unsorted/fn_0060fd00_tree.h"















































class fn_0060fd00_map : public fn_0060fd00_tree<fn_0060fd00_map>
{
public:
	void	fn_0060fd00();
	void	fn_006137d0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006137d0( root ); }
};

class fn_0060fdc0_map : public fn_0060fd00_tree<fn_0060fdc0_map>
{
public:
	void	fn_0060fdc0();
	void	eraseRight( _Nodeptr root ) { _Erase( root ); }
};

// The next two classes are in these headers; empty lines keep the line numbers.
#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"
















// MATCH-ONLY: the scalar deleting destructor is written out as a member.
// FUNCTION: STARFLEETOP 0x0060fce0
fn_0060f950_Object* fn_0060f950_Object::fn_0060fce0( unsigned char flags )
{
	this->~fn_0060f950_Object();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// The maps' destructors.
// FUNCTION: STARFLEETOP 0x0060fd00
void fn_0060fd00_map::fn_0060fd00()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060fdc0
void fn_0060fdc0_map::fn_0060fdc0()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060fe80
void fn_0060fe80_map::fn_0060fe80()
{
	destroy();
}

// FUNCTION: STARFLEETOP 0x0060ff40
void fn_0060ff40_map::fn_0060ff40()
{
	destroy();
}
