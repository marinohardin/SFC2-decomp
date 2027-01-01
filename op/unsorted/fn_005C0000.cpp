#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <stdlib.h>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tMapRelayS.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );	// the string inserter (unsorted/fn_00404000.cpp)

// HYPOTHESIS: each returns a news text in English (index 0) and German (index 1) for an
// empire or a map position, as those of unsorted/fn_005BF000.cpp do. Nothing in the
// bodies reads ecx, but 0x005b286e loads it with the object 0x005c19a3 returns.

// FUNCTION: STARFLEETOP 0x005c008d
tIdiom fn_005c19a3_Object::fn_005c008d( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005c0233( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005c03d9( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005c057f( tHexPoint position )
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

// FUNCTION: STARFLEETOP 0x005c0725
tIdiom fn_005c19a3_Object::fn_005c0725( std::string name )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "The ", name ) << " has discovered new terraforming techniques.";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream, name ) << " entdecken neue Terraforming-Techniken.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005c087e
tIdiom fn_005c19a3_Object::fn_005c087e( tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "Temporal vortex found in sector (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Vor\xfc" "bergehender Wirbel in Sektor (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") gefunden.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005c0a24
tIdiom fn_005c19a3_Object::fn_005c0a24()
{
	tIdiom idiom;
	std::stringstream stream;

	stream << "New alien lifeform discovered to be taking control of the minds of starship crews and making them fight their own race.";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	stream << "Neu entdeckte Lebensform \xfc" "bernimmt Kontrolle \xfc" "ber Gehirne von Raumschiffbesatzungen und zwingt sie, ihr eigenes Volk zu bek\xe4mpfen.";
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
