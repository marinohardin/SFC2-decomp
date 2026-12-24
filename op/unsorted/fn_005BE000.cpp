// Unit:      unsorted/fn_005BE000.cpp
// Functions: 0x005be272 to 0x005bef3b, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"

// HYPOTHESIS: each returns a news text in English (index 0) and German (index 1) for a map
// position. The buffer's str is called by the one symbol its body (0x00460e13) has.
// No class is known for them; nothing in the bodies reads ecx, so __stdcall stands in.

// FUNCTION: STARFLEETOP 0x005bebef
tIdiom __stdcall fn_005bebef( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Plague outbreak in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Seuche in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") ausgebrochen.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bed95
tIdiom __stdcall fn_005bed95( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Convoy lost in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Konvoi in Sektor  (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ")  verschollen.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bef3b
tIdiom __stdcall fn_005bef3b( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "New governor elected to system (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Neuer Gouverneur im System (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") gew\xe4hlt.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
