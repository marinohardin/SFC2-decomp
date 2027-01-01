// Unit:      unsorted/fn_006FA000.cpp
// Functions: 0x006fa190 to 0x006fa430, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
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

typedef nDataStore::tStreamable::iObjectIDInfoLookup::_Imp fn_006fa190_tree;

// The library's making of a node (<xtree>), written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x006fa190
template<> fn_006fa190_tree::_Nodeptr fn_006fa190_tree::_Buynode( _Nodeptr _Parg, char _Carg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof ( _Node ) );
	_Parent( _S ) = _Parg;
	_Color( _S ) = _Carg;
	_Isnil( _S ) = false;
	return ( _S );
}

// MATCH-ONLY: opens the protected _Buynode to the function below, which is never called and only
// makes the unit emit it: the library defines it inline.
struct fn_emit_006fa190_open : public fn_006fa190_tree
{
	void fn_emit_006fa190();
};

#pragma inline_depth(0)
void fn_emit_006fa190_open::fn_emit_006fa190()
{
	_Buynode( 0, _Red );
}
#pragma inline_depth()

// The library's copy of a value into raw memory (<xmemory>), written as a specialization so its body
// sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006fa1b0
template<> inline void _Construct( pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>* _P, const pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>& _V )
{
	new ( (void *)_P ) pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>( _V );
}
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

// MATCH-ONLY: makes VC6 emit the _Construct, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_006fa1b0( std::pair<const type_info* const, nDataStore::tStreamable::tObjectIDInfo>* value ) { std::_Construct( value, *value ); }
#pragma inline_depth()
