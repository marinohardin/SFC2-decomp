// Unit:      unsorted/fn_005BF000.cpp
// Functions: 0x005bf0e1 to 0x005bfee7, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tMapRelayS.h"

// HYPOTHESIS: each returns a news text in English (index 0) and German (index 1) for a map
// position. The buffer's str is called by the one symbol its body (0x00460e13) has.
// Nothing in the bodies reads ecx, but 0x005b286e loads it with the object 0x005c19a3 returns.

// FUNCTION: STARFLEETOP 0x005bf0e1
tIdiom fn_005c19a3_Object::fn_005bf0e1( tHexPoint position )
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

// FUNCTION: STARFLEETOP 0x005bf287
tIdiom fn_005c19a3_Object::fn_005bf287()
{
	tIdiom idiom;

	idiom.fn_005d39b7( 0, "Orion activity is on the rise." );
	idiom.fn_005d39b7( 1, "Orionische Aktivit\xe4ten nehmen zu." );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bf35d
tIdiom fn_005c19a3_Object::fn_005bf35d( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005bf503( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005bf6a9( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005bf84f( tHexPoint position )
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

// FUNCTION: STARFLEETOP 0x005bf9f5
tIdiom fn_005c19a3_Object::fn_005bf9f5( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "The population of sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") is on the decline.";
	idiom.fn_005d39b7( 0, stream.str() );

	stream.str( std::string() );

	stream << "Bev\xf6lkerungszahl in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") nimmt ab.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// The original prints the two coordinates in the other order here.
// FUNCTION: STARFLEETOP 0x005bfb9b
tIdiom fn_005c19a3_Object::fn_005bfb9b( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "New alien lifeform found on remote planet in sector (" << position.fn_005e8f21() << "," << position.fn_0055f269() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	stream.str( std::string() );

	stream << "Neue Lebensform auf abgelegenem Planeten in Sektor (" << position.fn_005e8f21() << "," << position.fn_0055f269() << ") entdeckt.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bfd41
tIdiom fn_005c19a3_Object::fn_005bfd41( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "A moon is in a decaying orbit in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	stream.str( std::string() );

	stream << "Abnehmende Umlaufbahn eines Mondes in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bfee7
tIdiom fn_005c19a3_Object::fn_005bfee7( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "A star has gone supernova in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	stream.str( std::string() );

	stream << "Stern in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") wurde zur Supernova.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}
