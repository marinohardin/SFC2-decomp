// Unit:      unsorted/fn_0058D000.cpp
// Functions: 0x0058d097 to 0x0058d68d, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/fn_0058d541_owner.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tSpecEntry.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the library allocator's construct() instantiation for tSpecEntry.
// FUNCTION: STARFLEETOP 0x0058d097
void fn_0058d097(tSpecEntry* _P, const tSpecEntry& _V)
{
	new ((void*)_P) tSpecEntry(_V);
}

// HYPOTHESIS: the same instantiation for tFighterSpecEntry, whose copy constructor it calls. The
// symbol table's name for the address carries the placeholder element class of
// unsorted/fn_0058C000.cpp.
// FUNCTION: STARFLEETOP 0x0058d0c4
void fn_0058d0c4(tFighterSpecEntry* _P, const tFighterSpecEntry& _V)
{
	new ((void*)_P) tFighterSpecEntry(_V);
}

// MATCH-ONLY: never called; makes VC6 emit the implicit assignment 0x0058d0f1 out of line.
void fn_0058d0f1_use(tFighterSpecEntry* to, const tFighterSpecEntry& from)
{
	*to = from;
}

// FUNCTION: STARFLEETOP 0x0058d0f1 ??4tFighterSpecEntry@@QAEAAV0@ABV0@@Z

// 0x0058d2dd and 0x0058d31e are the implicit assignment and copy constructor of the element of
// tFighterSpecEntry's array.

// MATCH-ONLY: never called; makes VC6 emit the implicit assignment 0x0058d2dd out of line.
void fn_0058d2dd_use(fn_0058a1f6_element* to, const fn_0058a1f6_element& from)
{
	*to = from;
}

// MATCH-ONLY: never called; the same for the copy constructor 0x0058d31e.
void fn_0058d31e_use(void* where, const fn_0058a1f6_element& from)
{
	new (where) fn_0058a1f6_element(from);
}

// FUNCTION: STARFLEETOP 0x0058d2dd ??4fn_0058a1f6_element@@QAEAAU0@ABU0@@Z

// FUNCTION: STARFLEETOP 0x0058d31e ??0fn_0058a1f6_element@@QAE@ABU0@@Z

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d3ee
void fn_0058d3ee()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d3fa
void fn_0058d3fa()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d406
void fn_0058d406()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d412
void fn_0058d412()
{
	atexit(fn_004bd431);
}

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: each returns a message in English (index 0) and German (index 1), the last two for
// a name. The buffer's str is called by the one symbol its body (0x00460e13) has. 0x00586eae calls
// the first on the object 0x0058eeca returns, as the callers of the other two do.

// FUNCTION: STARFLEETOP 0x0058d41e
tIdiom fn_0058d541_owner::fn_0058d41e()
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "You have received a new ship!";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Sie haben ein neues Schiff erhalten!";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x0058d541
tIdiom fn_0058d541_owner::fn_0058d541( std::string name )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "New ship available: ", name );
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Neues Schiff verf\xfcgbar: ", name );
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x0058d68d
tIdiom fn_0058d541_owner::fn_0058d68d( std::string name )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "New fighter available: ", name );
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Neuer Kampfj\xe4ger verf\xfcgbar: ", name );
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
