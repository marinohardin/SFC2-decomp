// Unit:      unsorted/fn_005BE000.cpp
// Functions: 0x005be272 to 0x005bef3b, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>

#include "unsorted/fn_00460e13_class.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"
#include "unsorted/tMapRelayS.h"
#include "unsorted/tMetaMapHex.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

// HYPOTHESIS: each returns a news text in English (index 0) and German (index 1) for an
// empire or a map position. The buffer's str is called by the one symbol its body (0x00460e13) has.
// Nothing in the bodies reads ecx, but every caller loads it with the object 0x005c19a3 returns.

// FUNCTION: STARFLEETOP 0x005be272
tIdiom fn_005c19a3_Object::fn_005be272( std::string empire, tMetaMapHex hex )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "Sector (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") has been attacked by the ", empire ) << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Sektor (" << hex.fn_00539f04() << "," << hex.fn_00539f50() << ") wurde von den ", empire ) << " angegriffen.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// MATCH-ONLY: leaves no code. Its calls after the block of 0x005be45b, which are never reached, take
// shares of VC6's inline budget, so that the stream's `vbase destructor' (0x00401fd2) is expanded,
// as in the original; what used that budget is not recovered.
inline int fn_005be45b_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x005be45b
tIdiom fn_005c19a3_Object::fn_005be45b( std::string empire, std::string second, std::string third )
{
	{
		tIdiom idiom;
		std::stringstream stream;

		fn_00404e8a( fn_00404e8a( fn_00404e8a( stream << "Warning!  Empire ", empire ) << " now has more economic points than the next two combined (", second ) << " and ", third ) << ").";
		idiom.fn_005d39b7( 0, stream.str() );

		( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

		fn_00404e8a( fn_00404e8a( fn_00404e8a( stream << "Achtung!  ", empire ) << " Haben jetzt mehr Wirtschaftspunkte als die ihnen folgenden zusammen (", second ) << " und ", third ) << ").";
		idiom.fn_005d39b7( 1, stream.str() );

		return idiom;
	}
	fn_005be45b_budget( (const int*)&empire );
	fn_005be45b_budget( (const int*)&empire );
	fn_005be45b_budget( (const int*)&empire );
	fn_005be45b_budget( (const int*)&empire );
}

// FUNCTION: STARFLEETOP 0x005be645
tIdiom fn_005c19a3_Object::fn_005be645( std::string empire, int newRank, int oldRank )
{
	tIdiom idiom;
	std::stringstream stream;
	bool lostRank = newRank < oldRank;

	if( lostRank )
		fn_00404e8a( stream << "The ", empire ) << " has lost rank, going from " << oldRank << " to " << newRank << ".";
	else
		fn_00404e8a( stream << "The ", empire ) << " has gained rank, going from " << oldRank << " to " << newRank << ".";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	if( lostRank )
		fn_00404e8a( stream << "Die ", empire ) << " mussten einen Rangverlust von " << oldRank << " zu " << newRank << " hinnehmen.";
	else
		fn_00404e8a( stream << "Die ", empire ) << " haben eine Rangaufwertung von " << oldRank << " zu " << newRank << " erreicht.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005be851
tIdiom fn_005c19a3_Object::fn_005be851( std::string empire, int rank, long points )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream << "The ", empire ) << " ranks at " << rank << " with " << points << " total economic points.";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Die ", empire ) << " halten den Rang " << rank << " mit " << points << " Wirtschaftspunkten.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bea13
tIdiom fn_005c19a3_Object::fn_005bea13( std::string empire, tHexPoint position )
{
	tIdiom idiom;
	std::stringstream stream;

	fn_00404e8a( stream, empire ) << " ambassador killed en route to system (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ").";
	idiom.fn_005d39b7( 0, stream.str() );

	( (fn_00460e13_class*)stream.rdbuf() )->str( std::string() );

	fn_00404e8a( stream << "Botschafter der", empire ) << " auf dem Weg zum System (" << position.fn_0055f269() << "," << position.fn_005e8f21() << ") get\xf6tet.";
	idiom.fn_005d39b7( 1, stream.str() );

	return idiom;
}

// FUNCTION: STARFLEETOP 0x005bebef
tIdiom fn_005c19a3_Object::fn_005bebef( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005bed95( tHexPoint position )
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
tIdiom fn_005c19a3_Object::fn_005bef3b( tHexPoint position )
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
