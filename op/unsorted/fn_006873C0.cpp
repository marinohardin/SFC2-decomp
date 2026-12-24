// Unit:      unsorted/fn_006873C0.cpp
// Functions: 0x006873c0 to 0x006874c0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tValueBase.h"

// HYPOTHESIS: tScrollRange is a tValueBase that adds nothing its destructor has to release.
class tScrollRange : public tValueBase
{
public:
	tScrollRange *fn_00687480( unsigned char flags );
};

// HYPOTHESIS: only the members the deleting destructor needs; the class is declared nowhere else.
class tScrollBox
{
public:
	virtual ~tScrollBox();
	tScrollBox *scalar_deleting_destructor( unsigned char flags );
};

#pragma inline_depth( 0 )	// MATCH-ONLY: the original calls this inline destructor
// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00687480
tScrollRange *tScrollRange::fn_00687480( unsigned char flags )
{
	this->tValueBase::~tValueBase();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006874a0
tScrollBox *tScrollBox::scalar_deleting_destructor( unsigned char flags )
{
	this->tScrollBox::~tScrollBox();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
