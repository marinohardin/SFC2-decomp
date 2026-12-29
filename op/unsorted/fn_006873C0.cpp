// Unit:      unsorted/fn_006873C0.cpp
// Functions: 0x006873c0 to 0x006874c0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tValueBase.h"

// The class is in unsorted/tScrollRange.h; empty lines keep the line numbers.
#include "unsorted/tScrollRange.h"





// The class is in unsorted/tScrollBox.h; empty lines keep the line numbers.
#include "unsorted/tScrollBox.h"

// MATCH-ONLY: 0x006874c0 expands these two, which the original also has out of line.
inline tControl::~tControl() { fn_00686060(); }
inline tScrollNotifier::~tScrollNotifier() {}

#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tLanguageTag.h"

int fn_006e4fe0( int a1 );	// defined in unsorted/fn_006E4000.cpp

// The tree whose _Buynode (0x00687790) the original's linker shares between the trees with 4-byte
// values, by the name the symbol table has.
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;
template<> fn_006dc680_tree::_Nodeptr fn_006dc680_tree::_Buynode( _Nodeptr _Parg, char _Carg );

// MATCH-ONLY: reaches the library tree's protected _Buynode without a call of its own.
struct fn_006873c0_access : public fn_006dc680_tree
{
	typedef fn_006dc680_tree::_Nodeptr nodeptr;
	using fn_006dc680_tree::_Buynode;
};

// MATCH-ONLY: the library's _Init (<xtree>), which 0x006873c0 expands, with the shared bodies it
// calls by names the evidence has: _Buynode, _Left (0x006e4fe0) and _Lmost (0x006454b0; the header
// of its claimed name holds the body, which this unit would copy, so tGLSurfMgr's name for it).
// The depth keeps the rest calls: one level less than the default 8.
#pragma inline_depth( 7 )
typedef std::set<tNotifiee *>::_Imp fn_00436a66_tree;
template<> inline void fn_00436a66_tree::_Init()
{
	_Nil = (_Nodeptr)( (fn_006873c0_access *)this )->_Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	*(_Nodeptr *)fn_006e4fe0( (int)_Nil ) = 0, _Right( _Nil ) = 0;
	_Head = (_Nodeptr)( (fn_006873c0_access *)this )->_Buynode( (fn_006873c0_access::nodeptr)_Nil, _Red );
	*(_Nodeptr *)( (tGLSurfMgr *)this )->tGLSurfMgr::mGetErrorCode() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: 0x006873c0 expands the constructors of all its bases (unsorted/tValueBase.h).
inline tNotifier::tNotifier() {}
inline tValueBase::tValueBase() {}
inline tMinMaxInt::tMinMaxInt()
{
	m1c = 1;
	m20 = 0;
	m18 = 0;
}

// FUNCTION: STARFLEETOP 0x006873c0
tScrollRange::tScrollRange()
	: m24( 1 )
{
}
#pragma inline_depth()

// The tree's rightmost link is the right child of its header node.
// FUNCTION: STARFLEETOP 0x00687460
template<> inline fn_00436a66_tree::_Nodeptr& fn_00436a66_tree::_Rmost() const
{
	return _Right( _Head );
}

// tScrollRange's implicit destructor: only the deleting destructor below calls it.
// FUNCTION: STARFLEETOP 0x00687470 ??1tScrollRange@@UAE@XZ

#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls the destructor
// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00687480
tScrollRange *tScrollRange::fn_00687480( unsigned char flags )
{
	this->tScrollRange::~tScrollRange();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006874a0
tScrollBox *tScrollBox::scalar_deleting_destructor( unsigned char flags )
{
	this->tScrollBox::~tScrollBox();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x006874c0
tScrollBox::~tScrollBox()
{
}

// The adjustor thunk of tScrollBox's deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x00687820 ??_EtScrollBox@@WOE@AEPAXI@Z

// MATCH-ONLY: 0x006873c0 expands the tree's _Init and calls its _Buynode, one level less than the
// default 8. The templates are instantiated here, at the end of the unit.
#pragma inline_depth( 7 )
