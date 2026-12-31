// Unit:      unsorted/fn_006FA000.cpp
// Functions: 0x006fa190 to 0x006fa430, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include <ios>

extern "C" int atexit(void (*func)(void));

typedef std::pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo> fn_006fa320_pair;

// HYPOTHESIS: a class whose destructor is the pair's (0x006f96f0, the symbol table's name).
class fn_006fa320_object
{
public:
	fn_006fa320_object* fn_006fa320( unsigned int flags );
};

// MATCH-ONLY: never called; instantiates the pair's destructor before inline expansion is switched
// off, so that its copy here has the string's destructor expanded, as the original's (0x006f96f0),
// and this unit emits no copy of the string's destructor (0x005f762d).
void fn_006fa320_use( fn_006fa320_pair* p )
{
	p->~fn_006fa320_pair();
}

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x006fa320
fn_006fa320_object* fn_006fa320_object::fn_006fa320( unsigned int flags )
{
	reinterpret_cast<fn_006fa320_pair*>( this )->fn_006fa320_pair::~fn_006fa320_pair();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006fa360
void fn_006fa360()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f881; its name is not known.
// FUNCTION: STARFLEETOP 0x006fa380
fn_0074d41f_Object g_00c7f881;
// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006fa3a0 is not defined in a unit yet.
void fn_006fa3a0();

// FUNCTION: STARFLEETOP 0x006fa390
void fn_006fa390()
{
	atexit(fn_006fa3a0);
}

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7f881; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x006fa3a0
void fn_006fa3a0()
{
	((std::ios_base::Init*)&g_00c7f881)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f880; its name is not known.
// FUNCTION: STARFLEETOP 0x006fa3e0
// FUNCTION: STARFLEETOP 0x006fa3d0
// FUNCTION: STARFLEETOP 0x006fa3c0
fn_0074d8ad_Object g_00c7f880;

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fa3f0
tID::tID()
	: fObjectID( 0 )
{
}

// FUNCTION: STARFLEETOP 0x006fa410
tID::tID( int32u objectID )
{
	fObjectID = objectID;
}

}
