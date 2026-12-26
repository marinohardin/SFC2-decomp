// Unit:      unsorted/fn_00687690.cpp
// Functions: 0x00687690 to 0x00687790, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSeqScene.h"
#include "unsorted/tTableBox.h"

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
