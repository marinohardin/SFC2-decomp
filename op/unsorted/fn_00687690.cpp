// Unit:      unsorted/fn_00687690.cpp
// Functions: 0x00687690 to 0x00687790, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSeqScene.h"
#include "unsorted/tTableBox.h"
#include <set>
#include "Common/SmartPtr.h"

class tLanguageTag;
typedef std::set< tSmartPtr<tLanguageTag> >::_Imp fn_006dc680_tree;

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x00687690 ??1tTableBox@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_00687690( tTableBox *p )
{
	p->tTableBox::~tTableBox();
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006876e0
tSeqScene *tSeqScene::scalar_deleting_destructor( unsigned char flags )
{
	this->tSeqScene::~tSeqScene();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00687700
tSeqScene::~tSeqScene()
{
	vfunction42();
}

// HYPOTHESIS: the address of the member at +0x11 of the object passed; the class is not known.
// FUNCTION: STARFLEETOP 0x00687770
char *fn_00687770( char *aObject )
{
	return aObject + 0x11;
}

// HYPOTHESIS: the address of the member at +0x08 of the object passed; the class is not known.
// FUNCTION: STARFLEETOP 0x00687780
char *fn_00687780( char *aObject )
{
	return aObject + 0x8;
}

// The library's _Buynode, which the original shares between the trees with 4-byte values.
// FUNCTION: STARFLEETOP 0x00687790
template<> fn_006dc680_tree::_Nodeptr fn_006dc680_tree::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Buynode above. Not a function
// of the original.
struct fn_00687790_use : public fn_006dc680_tree { void use(); };
#pragma inline_depth( 0 )
void fn_00687790_use::use() { _Buynode( 0, 0 ); }
#pragma inline_depth()
