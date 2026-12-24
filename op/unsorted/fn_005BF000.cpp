// Unit:      unsorted/fn_005BF000.cpp
// Functions: 0x005bf0e1 to 0x005bfee7, 10 in op/UNITS.tsv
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

// FUNCTION: STARFLEETOP 0x005bf0e1
tIdiom __stdcall fn_005bf0e1( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Orion terrorists blow up factory in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Orionische Terroristen sprengen Fabrik in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bf35d
tIdiom __stdcall fn_005bf35d( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Ancient alien ruins discovered in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Antike Alien-Ruinen in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") entdeckt.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bf503
tIdiom __stdcall fn_005bf503( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Ancient alien spacehulk found in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Antikes Alien-Raumschiffwrack in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") gefunden.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bf6a9
tIdiom __stdcall fn_005bf6a9( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Strange gravity waves were detected in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Seltsame Schwerkraftwellen in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") entdeckt.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bf84f
tIdiom __stdcall fn_005bf84f( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "The population of sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") is on the rise.";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Bev\xf6lkerungszahl in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") steigt an.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
