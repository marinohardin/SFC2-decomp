#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tMetaMapHex.h"

#include "Meta/Servers/Map/MapCtlrS.h"
// The classes are in Meta/Servers/Map/MapCtlrS.h; empty lines keep the line numbers.





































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

#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005bbcab_owner.h"
#include "unsorted/fn_005bc249_vector.h"

// The find of a std::map< long, float >, claimed in unsorted/tMetaMapHex.cpp (0x0053aa7a).
typedef std::map< long, float >::_Imp fn_0053aa7a_tree;
template<> fn_0053aa7a_tree::iterator fn_0053aa7a_tree::find( const long& _Kv );

// Finds the hex of the number with the highest planet or star base type.
// HYPOTHESIS: the map's value is an integer word, as in 0x005b8e01.
// MATCH-ONLY: the casts name the mask's bit position (0x005bb7d9) and the iterator's increment
// (0x0052e144) by their claims.
// FUNCTION: STARFLEETOP 0x005b8f68
bool tMapCtlrS::fn_005b8f68( int id, tHexPoint& point )
{
	tOptex::tGuard guard( &m_18 );

	int count = m_40 * m_44;
	bool found = false;
	int best = 0;
	for( int i = 0; i < count; i++ )
	{
		tMetaMapHex& hex = m_30[i];
		for( std::map< int32, float >::iterator it = hex.fn_0053a2fc().begin(); it != hex.fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
		{
			if( *(const int32*)&it->second == id )
			{
				int base = hex.fn_0053a35c();
				int planet = hex.fn_0053a33c();
				if( ( planet >= ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 1 ) && planet < ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 0x1000 ) ) ||
					( base >= ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 1 ) && base < ( (fn_005bbcab_owner*)this )->fn_005bb7d9( 0x20 ) ) )
				{
					if( best < base && best < planet )
					{
						best = base > planet ? base : planet;
						point = hex.fn_00539f9c();
						found = true;
					}
				}
			}
		}
	}

	guard.Leave();
	return found;
}

// Sorts the points of the hexes that have a planet or a star base into the vectors at +0x650, by
// the hex's value under the key 0.
// MATCH-ONLY: the vector's range erase is called by the name it is claimed under (0x005bc249).
// FUNCTION: STARFLEETOP 0x005b90b4
void tMapCtlrS::fn_005b90b4()
{
	tOptex::tGuard guard( &m_18 );

	int count = m_40 * m_44;
	int i;
	for( i = 0; i < 0x19; i++ )
	{
		( (fn_005bc249_vector*)&m_650[i] )->FUN_005bc249( (fn_005bc249_elem*)m_650[i].begin(), (fn_005bc249_elem*)m_650[i].end() );
	}
	for( i = 0; i < count; i++ )
	{
		tMetaMapHex& hex = m_30[i];
		if( hex.fn_0053a35c() != 0 || hex.fn_0053a33c() != 0 )
		{
			m_650[*(int32*)&( *hex.fn_0053a2fc().find( 0 ) ).second].push_back( hex.fn_00539f9c() );
		}
	}

	guard.Leave();
}

// Moves the point to the nearest hex of the number's own vector at +0x650; for the numbers 8 to 15
// without one, to the nearest hex of those it has a low tension with; for any other, to a random hex.
// HYPOTHESIS: here and in 0x005b9428 the original calls the nearest hex's two getters and drops the
// results; taken as the hex's index in the map, as 0x005b8e01 computes it, left unused.
// FUNCTION: STARFLEETOP 0x005b919c
bool tMapCtlrS::fn_005b919c( int id, tHexPoint& point )
{
	tOptex::tGuard guard( &m_18 );

	fn_005b90b4();

	std::vector< tHexPoint >& points = m_650[id];
	int count = points.size();
	if( count > 0 )
	{
		tHexPoint here( point );
		int best = 0;
		int bestDistance = 999999999;
		for( int i = 0; i < count; i++ )
		{
			tHexPoint hex( points[i] );
			int distance = abs( hex.fn_005e8f21() - here.fn_005e8f21() ) + abs( hex.fn_0055f269() - here.fn_0055f269() );
			if( distance < bestDistance )
			{
				bestDistance = distance;
				best = i;
			}
		}
		long index = points[best].fn_005e8f21() * m_40 + points[best].fn_0055f269();
		point = points[best];
	}
	else if( (unsigned int)id >= 8 && (unsigned int)id <= 15 )
	{
		tHexPoint nearest( -1, -1 );
		unsigned int nearestDistance = (unsigned int)-1;
		for( int i = 0; i < 0x19; i++ )
		{
			tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tension;
			if( m_574.fn_0053b478( id, i, tension ) && tension.field_0x14 < 0.5f && m_650[i].size() != 0 )
			{
				unsigned int distance;
				tHexPoint hex = fn_005b9428( m_650[i], point, &distance );
				if( distance < nearestDistance )
				{
					nearestDistance = distance;
					nearest = hex;
				}
			}
		}
		if( nearest.fn_005b6a5c( 0, 0 ) == true )
		{
			point = nearest;
		}
		else
		{
			return false;
		}
	}
	else
	{
		point = tHexPoint( rand() % m_40, rand() % m_44 );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x005b9428
tHexPoint tMapCtlrS::fn_005b9428( std::vector< tHexPoint >& points, const tHexPoint& point, unsigned int* distance )
{
	tHexPoint nearest;
	int best = 0;
	int bestDistance = 999999999;
	for( unsigned int i = 0; i < points.size(); i++ )
	{
		tHexPoint hex( points[i] );
		int current = abs( hex.fn_005e8f21() - point.fn_005e8f21() ) + abs( hex.fn_0055f269() - point.fn_0055f269() );
		if( current < bestDistance )
		{
			bestDistance = current;
			best = i;
		}
	}
	long index = points[best].fn_005e8f21() * m_40 + points[best].fn_0055f269();
	if( distance != 0 )
	{
		*distance = bestDistance;
	}
	return points[best];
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
	tMetaMapHex& cell = m_30[index];
	cell = hex;
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b9980
void tMapCtlrS::fn_005b9980( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	m_574.fn_0054e4dc( param_1 );

	guard.Leave();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only, and its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. With the body in view the compiler knows Leave cannot
// throw, so the function below keeps no unwind state for the matrix it returns.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x005b9ec0
tPoliticalTensionMatrix tMapCtlrS::fn_005b9ec0()
{
	tOptex::tGuard guard( &m_18 );
	return m_574;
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
