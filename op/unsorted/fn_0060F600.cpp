// Unit:      unsorted/fn_0060F600.cpp
// Functions: 0x0060f600 to 0x0060ff40, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   sdk-release (harness/units.json)

class c_tNetControl_8D00;

extern c_tNetControl_8D00 *g_00c3b628;

#define fn_0060f640_str_DELETING_DESTRUCTOR	// MATCH-ONLY: this unit defines 0x0060f620
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/Integer.h"
#include <string.h>
#include <stdlib.h>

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

// MATCH-ONLY: the scalar deleting destructor is written out as a member.
// FUNCTION: STARFLEETOP 0x0060f620
fn_0060f640_str* fn_0060f640_str::fn_0060f620( unsigned char flags )
{
	this->fn_0060f640_str::~fn_0060f640_str();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0060f6a0
fn_0060f640_str::~fn_0060f640_str()
{
	if ( m04 )
	{
		::operator delete( m04 );
		m04 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0060f6d0
const char *fn_0060f640_str::fn_0060f6d0()
{
	return m04 ? m04 : "";
}

// FUNCTION: STARFLEETOP 0x0060f6e0
int fn_0060f640_str::fn_0060f6e0()
{
	return m08;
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

// FUNCTION: STARFLEETOP 0x0060f770
bool fn_0060f640_str::fn_0060f770( const fn_0060f640_str & other ) const
{
	return !fn_0060f6f0( other );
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

// FUNCTION: STARFLEETOP 0x0060f810
fn_0060f640_str &fn_0060f640_str::fn_0060f810( const char * s )
{
	if ( m04 )
	{
		::operator delete( m04 );
		m04 = 0;
	}
	int length = 0;
	if ( s )
		length = strlen( s );
	if ( length == 0 )
	{
		m04 = 0;
		m08 = 0;
	}
	else
	{
		m04 = new char[length + 1];
		m08 = length;
		memcpy( m04, s, length + 1 );
	}
	return *this;
}

// HYPOTHESIS: the parameter is unused; its type follows the caller in tNetControl.cpp.
// FUNCTION: STARFLEETOP 0x0060f880
c_tNetControl_8D00 *fn_0060f880( int n )
{
	return g_00c3b628;
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global not identified; its destructor is the shared
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060f8b0
void fn_0060f8b0()
{
	atexit( fn_004bd431 );
}

#include <list>
#include <vector>

#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_0060fd00_tree.h"
#include "unsorted/fn_006137d0_Tree.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_00614270_owner.h"
#include "unsorted/fn_006141b0_class.h"
#include "unsorted/fn_00614330_Owner.h"

#define c_tNetControl_8D00_DESTRUCTOR	// MATCH-ONLY: for 0x0060f950
#include "unsorted/tNetControl.h"
#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: for 0x0060f950
#include "unsorted/fn_00432c88_Object.h"

#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/g_00c3b468_Owner.h"






































































































// FUNCTION: STARFLEETOP 0x0060f8f0
// FUNCTION: STARFLEETOP 0x0060f8e0
// FUNCTION: STARFLEETOP 0x0060f8d0
fn_0060f950_Object g_00c3b478;

// HYPOTHESIS: a static member at 0x00c3b468 built from the empty string.
// FUNCTION: STARFLEETOP 0x0060f930
// FUNCTION: STARFLEETOP 0x0060f920
// FUNCTION: STARFLEETOP 0x0060f910
fn_0060f640_str g_00c3b468_Owner::g_00c3b468 = "";

// FUNCTION: STARFLEETOP 0x0060f950
fn_0060f950_Object::fn_0060f950_Object()
	: field_08( fn_kInlineTwin )
{
	field_40 = 0;
	field_48 = 0;
	field_44 = 0;
	field_04 = false;
	field_08 = fn_00432c88_Object( fn_kInlineTwin );
	field_15c = 0;
	field_160 = 0;
	field_164 = 0;
	field_bc = 0;
	field_c0.fn_0060f810( 0 );
	field_cc.fn_0060f810( 0 );
	field_a8 = 0;
	field_130 = false;
	field_14c = 0;
	field_150 = 0;
	field_154 = 0;
	field_158 = 0;
	field_134 = 0;
	if ( !g_00c3b628 )
		g_00c3b628 = this;
	if ( !g_00c3b62c )
		g_00c3b62c = new fn_00614330_Owner;
	field_5c.eraseAll( field_5c.begin(), field_5c.end() );
	InitializeCriticalSection( &field_168 );
	InitializeCriticalSection( &field_180 );
	InitializeCriticalSection( &field_198 );
}

// MATCH-ONLY: define this after 0x0060f950. Seeing the constructor before the caller
// changes the caller from byte 349 onward.
// FUNCTION: STARFLEETOP 0x0060f600
fn_0060f640_str::fn_0060f640_str()
{
	m04 = 0;
	m08 = 0;
}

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
