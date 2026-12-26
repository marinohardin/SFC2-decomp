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

// HYPOTHESIS: 0x00613850 is the library's _Init of these trees; which map's is not known, so it
// keeps its address as its name.
class fn_00613850_tree : public fn_0060fd00_imp
{
public:
	void	fn_00613850();
};

// MATCH-ONLY: the library's constructor and destructor as specializations: the constructor calls
// _Init by its address, always expanded in 0x0060f950, and no copy of the destructor is emitted.
template<> __forceinline fn_0060fd00_imp::_Tree( const std::less<char>& _Parg, bool _Marg, const std::allocator<eMapObjectType>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	( (fn_00613850_tree *)this )->fn_00613850();
}
template<> fn_0060fd00_imp::~_Tree();

class fn_0060fd00_map : public fn_0060fd00_tree<fn_0060fd00_map>
{
public:
	void	fn_0060fd00();
	void	fn_006137d0( _Nodeptr root );
	void	eraseRight( _Nodeptr root ) { fn_006137d0( root ); }
	// MATCH-ONLY: the library's range erase, which 0x0060f950 expands, with its _Erase by the
	// claimed name; __forceinline because VC6 leaves the plain form a call there.
	__forceinline iterator	eraseAll( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
			{
				// MATCH-ONLY: first++, by the shared _Inc the original calls (0x00613c70).
				iterator next = first;
				( (fn_00613c70_tree::iterator *)&first )->_Inc();
				erase( next );
			}
			return first;
		}
		else
		{
			( (fn_006137d0_Tree *)this )->fn_006137d0( (fn_006137d0_Node *)_Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
};

class fn_0060fdc0_map : public fn_0060fd00_tree<fn_0060fdc0_map>
{
public:
	void	fn_0060fdc0();
	void	eraseRight( _Nodeptr root ) { _Erase( root ); }
};

#include "unsorted/fn_0060fe80_map.h"
#include "unsorted/fn_0060ff40_map.h"

// HYPOTHESIS: a global at 0x00c3b478 of an unnamed class; its constructor 0x0060f950 and destructor 0x00610000 are out of line.
// Its vtable (0x007b64a8) has room for the 41 slots of c_tNetControl_8D00, and 0x0060f880 returns
// the object as one. The members' types are read from the constructor; which map is of which type
// follows the order of the maps' destructors.
class fn_0060f950_Object : public c_tNetControl_8D00
{
public:
	fn_0060f950_Object();
	~fn_0060f950_Object();
	fn_0060f950_Object* fn_0060fce0( unsigned char flags );

	bool				field_04;
	fn_00432c88_Object	field_08;
	fn_00614270_owner	field_18;
	int					field_40;
	int					field_44;
	int					field_48;
	std::vector<int>	field_4c;
	fn_0060fd00_map		field_5c;
	std::vector<int>	field_70;
	fn_0060fdc0_map		field_80;
	fn_0060fe80_map		field_94;
	int					field_a8;
	int					field_ac;
	std::list<int>		field_b0;
	int					field_bc;
	fn_0060f640_str		field_c0;
	fn_0060f640_str		field_cc;
	fn_006141b0_class	field_d8;
	fn_0060ff40_map		field_11c;
	bool				field_130;
	int					field_134;
	int					field_138;
	std::vector<int>	field_13c;
	int					field_14c;
	int					field_150;
	int					field_154;
	int					field_158;
	int					field_15c;
	int					field_160;
	int					field_164;
	CRITICAL_SECTION	field_168;
	CRITICAL_SECTION	field_180;
	CRITICAL_SECTION	field_198;
};
// FUNCTION: STARFLEETOP 0x0060f8e0
// FUNCTION: STARFLEETOP 0x0060f8d0
fn_0060f950_Object g_00c3b478;

// HYPOTHESIS: a global at 0x00c3b468 built from the empty string.
// The function that registers the destructor with _atexit follows, outside this claim.
// FUNCTION: STARFLEETOP 0x0060f910
fn_0060f640_str g_00c3b468 = "";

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
