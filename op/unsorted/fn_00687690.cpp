// Unit:      unsorted/fn_00687690.cpp
// Functions: 0x00687690 to 0x00687790, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSeqScene.h"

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
