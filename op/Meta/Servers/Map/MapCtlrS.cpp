#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the class of the member at tMapCtlrS +0x574; its name is not recovered, only the
// callee at 0x0054e4dc is known.
class fn_0054e4dc_Object
{
public:
	void fn_0054e4dc( unsigned long param_1 );
};

#include "unsorted/fn_005430ad_owner.h"

// HYPOTHESIS: the functions of this unit that lock +0x18 belong to tMapCtlrS (RTTI name, named
// after the file; its estimated size covers these offsets). Only the members used are declared.
class tMapCtlrS
{
public:
	// HYPOTHESIS: 0x005b8e01 uses the same object for the point, ID and move calls.
	void fn_005b8e01( fn_005430ad_owner& character );
	// HYPOTHESIS: both helpers take the ID and write a tHexPoint, returning a flag in AL.
	bool fn_005b919c( int id, tHexPoint& point );
	bool fn_005b8f68( int id, tHexPoint& point );
	void fn_005b9549( tMetaMapHex hex );
	void fn_005b9980( unsigned long param_1 );
	void fn_005b9f12( unsigned long param_1 );
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b9f5c();
	int fn_005baa25( const std::string& param_1 );
	char m_00[0x18];
	tOptex m_18;
	char m_2c[0x30 - 0x18 - sizeof( tOptex )];
	// The original reads the vector bounds at +0x34 and +0x38, then indexes 0xd0-byte hexes.
	std::vector< tMetaMapHex > m_30;
	long m_40;
	char m_44[0x574 - 0x44];
	fn_0054e4dc_Object m_574;
	char m_575[0x5d4 - 0x574 - sizeof( fn_0054e4dc_Object )];
	// HYPOTHESIS: the element type is not recovered; the Lock called on it (0x0042c709) is shared
	// by several wrappers and is named for the vector of int.
	tSingleAccessWrapper< std::vector< int > > m_5d4;
};

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005b8e01
void tMapCtlrS::fn_005b8e01( fn_005430ad_owner& character )
{
	tOptex::tGuard guard( &m_18 );
	{
		tHexPoint location = character.fn_005434b1();
		if ( !( location != tHexPoint( -1, -1 ) ) ) {
			nException::tValidationFailed failed(
				"location != tHexPoint( -1, -1 )",
				"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Map\\MapCtlrS.cpp", 970 );
			failed.ReportException();
		}

		tMetaMapHex& hex = m_30[location.fn_005e8f21() * m_40 + location.fn_0055f269()];
		std::map< int32, float >::iterator it = hex.fn_0053a2fc().begin();
		bool found = false;
		for ( ; it != hex.fn_0053a2fc().end(); ++it ) {
			// HYPOTHESIS: the value is the integer word of fn_0053a6cc_map::node
			// at +0x10. As in TaskPrepareMatchedMission, the accessor exposes a
			// float, but 0x005b8edc compares the stored word without conversion.
			if ( *(const int32u*)&it->second == (int32u)character.fn_005434a3() ) {
				found = true;
				break;
			}
		}
		if ( !found ) {
			tHexPoint point( 0, 0 );
			if ( fn_005b919c( character.fn_005434a3(), point ) ||
				 fn_005b8f68( character.fn_005434a3(), point ) ) {
				character.fn_00543a20( point );
			}
		}
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9549
void tMapCtlrS::fn_005b9549( tMetaMapHex hex )
{
	tOptex::tGuard guard( &m_18 );
	long index = hex.fn_00539f50() * m_40 + hex.fn_00539f04();
	long size = m_30.size();
	if( !( ( index > -1 ) && ( index < size ) ) )
	{
		nException::tValidationFailed failed(
			"( index > -1 ) && ( index < size )",
			"F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Map\\MapCtlrS.cpp", 1243 );
		failed.ReportException();
	}
	m_30[index] = hex;
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9980
void tMapCtlrS::fn_005b9980( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	m_574.fn_0054e4dc( param_1 );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9f12
void tMapCtlrS::fn_005b9f12( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	m_574.fn_0054e4dc( param_1 );

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9f5c
tSingleAccessWrapper< std::vector< int > >::iPtr tMapCtlrS::fn_005b9f5c()
{
	return m_5d4.Lock();
}

#include "Common/Exceptions/Validate.h"
// HYPOTHESIS: the free-function form and char return type are inferred from the calls.
char fn_0040503b( const std::string& param_1, char* param_2 );

// FUNCTION: STARFLEETOP 0x005baa25
int tMapCtlrS::fn_005baa25( const std::string& param_1 )
{
	int race = -2;

	if( fn_0040503b( param_1, "Federation" ) )
	{
		race = 0;
	}
	else if( fn_0040503b( param_1, "Klingon" ) )
	{
		race = 1;
	}
	else if( fn_0040503b( param_1, "Romulan" ) )
	{
		race = 2;
	}
	else if( fn_0040503b( param_1, "Lyran" ) )
	{
		race = 3;
	}
	else if( fn_0040503b( param_1, "Hydran" ) )
	{
		race = 4;
	}
	else if( fn_0040503b( param_1, "Gorn" ) )
	{
		race = 5;
	}
	else if( fn_0040503b( param_1, "ISC" ) )
	{
		race = 6;
	}
	else if( fn_0040503b( param_1, "Mirak" ) )
	{
		race = 7;
	}
	else if( fn_0040503b( param_1, "LDR" ) )
	{
		race = 19;
	}
	else if( fn_0040503b( param_1, "WYN" ) )
	{
		race = 20;
	}
	else if( fn_0040503b( param_1, "Andro" ) )
	{
		race = 22;
	}
	else if( fn_0040503b( param_1, "Orion" ) )
	{
		race = 16;
	}
	else if( fn_0040503b( param_1, "OrionOrion" ) )
	{
		race = 8;
	}
	else if( fn_0040503b( param_1, "OrionKorgath" ) )
	{
		race = 9;
	}
	else if( fn_0040503b( param_1, "OrionPrime" ) )
	{
		race = 10;
	}
	else if( fn_0040503b( param_1, "OrionTigerHeart" ) )
	{
		race = 11;
	}
	else if( fn_0040503b( param_1, "OrionBeastRaiders" ) )
	{
		race = 12;
	}
	else if( fn_0040503b( param_1, "OrionSyndicate" ) )
	{
		race = 13;
	}
	else if( fn_0040503b( param_1, "OrionWyldeFire" ) )
	{
		race = 14;
	}
	else if( fn_0040503b( param_1, "OrionCamboro" ) )
	{
		race = 15;
	}
	else if( fn_0040503b( param_1, "Tholian" ) )
	{
		race = 18;
	}
	else if( fn_0040503b( param_1, "Jindarian" ) )
	{
		race = 21;
	}
	else if( fn_0040503b( param_1, "Neutral" ) )
	{
		race = 23;
	}
	else if( fn_0040503b( param_1, "Monster" ) )
	{
		race = 17;
	}
	else
	{
		nException::tValidationFailed failed( "0", "F:\\Projects\\Taldren\\Projects\\SFC2_5\\Meta\\Servers\\Map\\MapCtlrS.cpp", 2082 );
		failed.ReportException();
	}

	return race;
}
