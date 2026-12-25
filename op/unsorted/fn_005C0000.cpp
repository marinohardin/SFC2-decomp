#include <sstream>
#include <string>
#include <stdlib.h>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"

// HYPOTHESIS: each returns a news text in English (index 0) and German (index 1) for a map
// position, as those of unsorted/fn_005BF000.cpp do. No class is known for them; nothing in the
// bodies reads ecx, so __stdcall stands in.

// FUNCTION: STARFLEETOP 0x005c008d
tIdiom __stdcall fn_005c008d( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "There have been reports of phaser malfunctions in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Berichte \xfc" "ber Phaser-Funktionsst\xf6rungen in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005c0233
tIdiom __stdcall fn_005c0233( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Distress call sent out from sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Notruf aus Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") empfangen.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005c03d9
tIdiom __stdcall fn_005c03d9( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Rich mineral deposits found in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Reiche Mineralvorkommen in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") gefunden.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005c057f
tIdiom __stdcall fn_005c057f( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Rebel forces captured in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Rebellenstreitkr\xe4" "fte in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") gefasst.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

void fn_004bd431();

// HYPOTHESIS: arranges at exit the cleanup that Ghidra labels tApp3dBase::vfunction5, unconfirmed.
// FUNCTION: STARFLEETOP 0x005c0b85
void fn_005c0b85()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c0b91
void fn_005c0b91()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c0b9d
void fn_005c0b9d()
{
	atexit(fn_004bd431);
}
