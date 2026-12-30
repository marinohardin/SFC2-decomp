#include <vector>
#include <string>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tMetaMapHex.h"
#define FN_005AAE14_VECTOR_COPY	// MATCH-ONLY: declares the copy constructor defined below
#include "Meta/Servers/Map/MapCtlrS.h"
// The classes are in Meta/Servers/Map/MapCtlrS.h; empty lines keep the line numbers.
#include "unsorted/fn_00572ac3_vector.h"	// the shared copies of two library members
#include "unsorted/fn_0060b19d_insert.h"



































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
#include "unsorted/fn_0053aa7a_find.h"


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

#include <math.h>
#include "unsorted/fn_0054dc44_list.h"
#include "unsorted/fn_005bc938_elem.h"
#include "unsorted/tDistanceToEmpireBase.h"

// HYPOTHESIS: the 32-byte element of the vector at +0xc0 (fn_005bc938_elem): a hex, its star base
// and planet types, and its value under the key 0, taken to be the race.
struct fn_005b9610_base
{
	tHexPoint m_00;
	int32 m_14;
	int32 m_18;
	int32 m_1c;
};

// Collects the hexes that have a star base or a planet of the listed types into the vector at +0xc0.
// FUNCTION: STARFLEETOP 0x005b9610
void tMapCtlrS::fn_005b9610()
{
	tOptex::tGuard guard( &m_18 );

	for( std::vector< tMetaMapHex >::iterator hex = m_30.begin(); hex != m_30.end(); ++hex )
	{
		int32 base = hex->fn_0053a35c();
		int32 planet = hex->fn_0053a33c();
		bool wanted = false;
		if( base == 1 || base == 2 || base == 4 )
		{
			wanted = true;
		}
		if( ( planet >= 1 && planet <= 4 ) || ( planet >= 8 && planet <= 0x20 ) )
		{
			wanted = true;
		}
		if( wanted )
		{
			tHexPoint point = hex->fn_00539f9c();
			int32 race = *(int32*)&( *hex->fn_0053a2fc().find( 0 ) ).second;
			fn_005b9610_base entry;
			entry.m_14 = base;
			entry.m_18 = planet;
			entry.m_00 = point;
			entry.m_1c = race;
			m_c0.fn_005bbeaa( (const fn_005bc938_elem&)entry );
		}
	}

	guard.Leave();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only, and its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. With the body in view the compiler knows Leave cannot
// throw, so 0x005b9779 and 0x005b9ec0 set no unwind state before the guard's release.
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

// MATCH-ONLY: the vector's copy constructor (0x005bbe42) is claimed on the library's vector, in
// unsorted/fn_005BB000.cpp; this calls it by that name.
typedef std::vector< fn_005bc938_elem > fn_005bbe42_vector;
template<> fn_005bbe42_vector::vector( const std::vector< fn_005bc938_elem >& x );

inline fn_005aae14_vector::fn_005aae14_vector( const fn_005aae14_vector& other )
{
	( (fn_005bbe42_vector*)this )->fn_005bbe42_vector::vector( (const fn_005bbe42_vector&)other );
}

// FUNCTION: STARFLEETOP 0x005b9727
fn_005aae14_vector tMapCtlrS::fn_005b9727()
{
	tOptex::tGuard guard( &m_18 );
	return m_c0;
}

// Lists, for each race with a base, the distance from the location to its nearest base, and gives each
// entry its closeness relative to the others.
// FUNCTION: STARFLEETOP 0x005b9779
fn_0054dc44_list tMapCtlrS::fn_005b9779( tHexPoint location )
{
	tOptex::tGuard guard( &m_18 );
	fn_0054dc44_list distances;

	std::vector< fn_005b9610_base >& bases = (std::vector< fn_005b9610_base >&)m_c0;
	for( std::vector< fn_005b9610_base >::iterator base = bases.begin(); base != bases.end(); ++base )
	{
		double x = location.fn_0055f269() - base->m_00.fn_0055f269();
		double y = location.fn_005e8f21() - base->m_00.fn_005e8f21();
		long distance = (long)sqrt( x * x + y * y );

		bool found = false;
		fn_0054dc44_node* node;
		for( node = distances.head->next; node != distances.head; node = node->next )
		{
			if( base->m_1c == ( (tDistanceToEmpireBase*)node->value )->dc_GetEmpire() )
			{
				found = true;
				break;
			}
		}
		if( !found )
		{
			tDistanceToEmpireBase entry( base->m_1c, distance );
			distances.fn_0054dc44( fn_0054dc44_iterator( distances.head ), (const fn_0054dc44_element&)entry );
		}
		else if( ( (tDistanceToEmpireBase*)node->value )->fn_005b64dc() > distance )
		{
			( (tDistanceToEmpireBase*)node->value )->fn_005b64f9( distance );
		}
	}

	long farthest = 0;
	long nearest = 9999999;
	fn_0054dc44_node* node;
	for( node = distances.head->next; node != distances.head; node = node->next )
	{
		tDistanceToEmpireBase& entry = *(tDistanceToEmpireBase*)node->value;
		if( entry.fn_005b64dc() < nearest )
		{
			nearest = entry.fn_005b64dc();
		}
		if( entry.fn_005b64dc() > farthest )
		{
			farthest = entry.fn_005b64dc();
		}
	}

	float most = (float)farthest;
	long range = (long)( most - nearest );
	for( node = distances.head->next; node != distances.head; node = node->next )
	{
		tDistanceToEmpireBase& entry = *(tDistanceToEmpireBase*)node->value;
		entry.fn_005b64bb( ( most - entry.fn_005b64dc() ) / (float)range );
	}

	return distances;
}

// FUNCTION: STARFLEETOP 0x005b9980
void tMapCtlrS::fn_005b9980( unsigned long param_1 )
{
	tOptex::tGuard guard( &m_18 );

	m_574.fn_0054e4dc( param_1 );

	guard.Leave();
}

#include "unsorted/fn_005c478f_Holder.h"

// Sets each tension of the empire's vector from the settings' lists for that empire: the value
// beside the other empire's name, or 400 when the list does not name it.
// FUNCTION: STARFLEETOP 0x005b99ca
void tMapCtlrS::fn_005b99ca( tPoliticalTensionMatrix::tPoliticalTensionVector& tensions )
{
	const std::vector< std::string >* names;
	const std::vector< int32 >* values;

	switch( tensions.field_0xc )
	{
		case 0:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c488c();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c48a9();
			break;
		case 1:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c48c6();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c48e6();
			break;
		case 2:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4906();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4926();
			break;
		case 3:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4946();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4966();
			break;
		case 4:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4986();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c49a6();
			break;
		case 5:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c49c6();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c49e6();
			break;
		case 6:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4a06();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4a26();
			break;
		case 7:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4a46();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4a66();
			break;
		case 16:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4c86();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ca6();
			break;
		case 8:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4a86();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4aa6();
			break;
		case 9:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ac6();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ae6();
			break;
		case 10:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4b06();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4b26();
			break;
		case 11:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4b46();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4b66();
			break;
		case 12:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4b86();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ba6();
			break;
		case 13:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4bc6();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4be6();
			break;
		case 14:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4c06();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4c26();
			break;
		case 15:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4c46();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4c66();
			break;
		case 17:
			names = (const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4cc6();
			values = (const std::vector< int32 >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4ce6();
			break;
		default:
			return;
	}

	for( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::iterator tension = tensions.field_0x10.begin(); tension != tensions.field_0x10.end(); ++tension )
	{
		int race = tension->field_0xc;
		int index = 0;
		bool found = false;
		for( std::vector< std::string >::const_iterator name = names->begin(); name != names->end(); ++name )
		{
			if( race == fn_005baa25( *name ) )
			{
				found = true;
				break;
			}
			++index;
		}
		if( found )
		{
			tension->field_0x10 = (*values)[index];
		}
		else
		{
			tension->field_0x10 = 400;
		}
	}
}

#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/fn_005bc018_vector.h"
#include "unsorted/fn_005bc10e_vector.h"
#include "unsorted/fn_005bc138_vector.h"
#include "unsorted/fn_005c4535_Holder.h"
#include "unsorted/fn_005c455e_Holder.h"

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector< std::string >::~vector();

// The copy unsorted/fn_00427382.cpp defines (0x004277ae).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >::~vector();

// MATCH-ONLY: calls the string vector's copy constructor by the name its body is claimed under.
template<> inline std::vector< std::string >::vector( const std::vector< std::string >& _X )
{
	( (fn_0046180d_Vector*)this )->fn_0046180d_Vector::fn_0046180d_Vector( (const fn_0046180d_Vector&)_X );
}

// MATCH-ONLY: calls the copy constructor (0x00571b81) by the name its body is claimed under.
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// MATCH-ONLY: the library's inline push_back over the three inserts 0x005b9c7a calls, each by the
// name it is claimed under; the inline call loads the vector before it pushes the element.
inline void fn_emit_005b9c7a( fn_005bc138_vector& all, const fn_005bc138_elem& value )
{
	all.FUN_005bc138( all._Last, value );
}

inline void fn_emit_005b9c7a( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& all, const tPoliticalTensionMatrix::tPoliticalTensionVector& value )
{
	( (fn_005bc10e_vector&)all ).FUN_005bc10e( (fn_005bc10e_elem*)all.end(), (const fn_005bc10e_elem&)value );
}

inline void fn_emit_005b9c7a( std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension >& all, const tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension& value )
{
	( (fn_005bc018_vector&)all ).FUN_005bc0de( (fn_005bb6fc_elem*)all.end(), (const fn_005bb6fc_elem&)value );
}

// Fills the matrix with a vector for each empire and in each a tension with every empire, sets the
// tensions from the settings, and gives each its share of the highest in its vector. The original
// copies four of the settings' lists and collects the empires, and uses none of them; its test of the
// numbers 16 and 17 is always true.
// HYPOTHESIS: the second loop's test and its two equal branches. The compiler merges them and leaves
// no instruction of the test; without them the settings' address, not the index, gets ebx.
// MATCH-ONLY: the casts name the settings' getters and the vectors' inserts as they are claimed.
// FUNCTION: STARFLEETOP 0x005b9c7a
void tMapCtlrS::fn_005b9c7a()
{
	typedef tPoliticalTensionMatrix::tPoliticalTensionVector tVector;
	typedef tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension tTension;

	tOptex::tGuard guard( &m_18 );

	std::vector< std::string > firstNames( *(const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4852() );
	fn_005717f7_vector firstValues( *(const fn_00571b81_vector*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c486f() );
	std::vector< std::string > secondNames( *(const std::vector< std::string >*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4818() );
	fn_005717f7_vector secondValues( *(const fn_00571b81_vector*)( (fn_005c478f_Holder*)&m_d0 )->FUN_005c4835() );
	fn_005717f7_vector empires;

	int i;
	for( i = 0; i < 25; i++ )
	{
		int32 empire = ( (std::vector< int32 >&)m_58 )[i];
		bool wanted = false;
		if( i >= 16 || i <= 17 )
		{
			wanted = true;
		}
		if( empire != -1 || wanted )
		{
			fn_emit_005b9c7a( (fn_005bc138_vector&)empires, (const fn_005bc138_elem&)empire );
			tVector tensions;
			tensions.field_0xc = i;
			fn_emit_005b9c7a( m_574.field_0x48, tensions );
		}
	}

	for( i = 0; i < 25; i++ )
	{
		for( int j = 0; j < 25; j++ )
		{
			tTension tension;
			if( i >= 16 || i <= 17 )
			{
				tension.field_0xc = j;
				tension.field_0x10 = 0;
				fn_emit_005b9c7a( m_574.field_0x48[i].field_0x10, tension );
			}
			else
			{
				tension.field_0xc = j;
				tension.field_0x10 = 0;
				fn_emit_005b9c7a( m_574.field_0x48[i].field_0x10, tension );
			}
		}
	}

	std::vector< tVector >::iterator it;
	for( it = m_574.field_0x48.begin(); it != m_574.field_0x48.end(); ++it )
	{
		fn_005b99ca( *it );
	}

	for( it = m_574.field_0x48.begin(); it != m_574.field_0x48.end(); ++it )
	{
		int32 most = 0;
		for( std::vector< tTension >::iterator other = it->field_0x10.begin(); other != it->field_0x10.end(); ++other )
		{
			if( (int32)other->field_0x10 > most )
			{
				most = other->field_0x10;
			}
		}
		for( std::vector< tTension >::iterator tension = it->field_0x10.begin(); tension != it->field_0x10.end(); ++tension )
		{
			if( most > 0.0 )
			{
				tension->field_0x14 = (float)(int32)tension->field_0x10 / most;
			}
			else
			{
				tension->field_0x14 = 0.0f;
			}
		}
	}

	m_574.field_0x58 = ( (fn_005c4535_Holder*)&m_d0 )->FUN_005c4535();
	m_574.field_0x5c = ( (fn_005c455e_Holder*)&m_d0 )->FUN_005c455e();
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

#include "unsorted/fn_005a616c_class.h"
#include "unsorted/fn_005ab700_pointer.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy, 0x004296c8, is
// claimed in unsorted/tClientCharacter.cpp): 0x005ba488 sets no unwind state before the call. The SDK
// declares no throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

#include <algorithm>
#include <map>
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005bbfb1_owner.h"
#include "unsorted/fn_005bc2a0_vector.h"
#include "unsorted/fn_005bc324_set.h"
#include "unsorted/fn_005bc3bb_set.h"
#include "unsorted/fn_005bc478_set.h"
#include "unsorted/tEmpireEconomicStatus.h"

// The library copies claimed in unsorted/fn_005BB000.cpp (0x005bbf50) and unsorted/fn_005BD000.cpp
// (0x005bd410).
template<> long& std::map<int, long>::operator[]( const int& _Kv );
namespace std
{
template<> void _Sort_0( tEmpireEconomicStatus* _F, tEmpireEconomicStatus* _L, tEmpireEconomicStatus* );
}

// HYPOTHESIS: the three std::maps of 0x005b9f79: the status of each empire, the empire of each rank
// and the rank of each empire.
// MATCH-ONLY: the constructor, the inserts and the destructors are claimed on classes of their own;
// these reach them by those names, with the library map's inline constructor and operator[].
struct fn_005bbf18_map : public fn_005bc3de_tree
{
	explicit fn_005bbf18_map( const _Pr& pred = _Pr(), const _A& al = _A() ) : fn_005bc3de_tree( pred, false, al ) {}
	~fn_005bbf18_map() { ( (fn_005bc161_tree*)this )->FUN_005bbf18(); }
	tDistanceToEmpireBase*& operator[]( const int& key )
	{
		fn_005bc324_tree::iterator p = ( (fn_005bc324_set*)this )->FUN_005bc324( (const int&)std::pair<const int, long>( key, long() ) ).first;
		return (tDistanceToEmpireBase*&)( (fn_0052e144_Node*)p._Ptr )->value.m_04;
	}
};

struct fn_005bbf79_map : public fn_005bc3de_tree
{
	explicit fn_005bbf79_map( const _Pr& pred = _Pr(), const _A& al = _A() ) : fn_005bc3de_tree( pred, false, al ) {}
	~fn_005bbf79_map() { ( (fn_005bc161_tree*)this )->FUN_005bbf79(); }
	int& operator[]( const int& key )
	{
		fn_005bc324_tree::iterator p = ( (fn_005bc3bb_set*)this )->FUN_005bc3bb( (const int&)std::pair<const int, long>( key, long() ) ).first;
		return ( (fn_0052e144_Node*)p._Ptr )->value.m_04;
	}
};

struct fn_005bbfda_map : public fn_005bc3de_tree
{
	explicit fn_005bbfda_map( const _Pr& pred = _Pr(), const _A& al = _A() ) : fn_005bc3de_tree( pred, false, al ) {}
	~fn_005bbfda_map() { ( (fn_005bc161_tree*)this )->FUN_005bbfda(); }
	int& operator[]( const int& key )
	{
		fn_005bc324_tree::iterator p = ( (fn_005bc478_set*)this )->FUN_005bc478( (const int&)std::pair<const int, long>( key, long() ) ).first;
		return ( (fn_0052e144_Node*)p._Ptr )->value.m_04;
	}
};

// The object 0x005c19a3 returns on the controller's relay makes the news texts (unsorted/fn_005BE000.cpp).
#include "unsorted/tMapRelayS.h"
#define NEWS_TEXTS ( (fn_005c19a3_Object*)( (tMapRelayS*)m_a8 )->fn_005c19a3() )

// Adds up each empire's economic points from its hexes, starting a status for an empire that has
// none, sorts the statuses, and gives out the news of the ranks that changed and of a leader with
// more points than the next two. Its own message calls it tMapCtlrS::UpdateEmpireEconomicStatus.
// HYPOTHESIS: the vector's element is tEmpireEconomicStatus, as in 0x005ab700, whose getters are folded
// with tDistanceToEmpireBase's.
// MATCH-ONLY: the casts name the folded callees each by its one symbol. The order in which the last
// three pointers are declared decides which of the two points is read first.
// FUNCTION: STARFLEETOP 0x005b9f79
void tMapCtlrS::fn_005b9f79()
{
	typedef std::vector< tDistanceToEmpireBase > tStatuses;

	tOptex::tGuard guard( &m_18 );

	fn_005bbf18_map statusOf;
	fn_005bbf79_map empireAt;
	fn_005bbfda_map rankOf;

	fn_005ab700_pointer locked( this );
	tAccessPointer_005ab93f& statuses = (tAccessPointer_005ab93f&)locked;

	std::vector< tMetaMapHex >::iterator hex;
	for( hex = m_30.begin(); hex != m_30.end(); ++hex )
	{
		for( std::map< int32, float >::iterator it = hex->fn_0053a2fc().begin(); it != hex->fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
		{
			long kind = it->first;
			long empire = *(const int32*)&it->second;
			std::vector< long >* empires = 0;
			switch( kind )
			{
				case 0:
					empires = (std::vector< long >*)&m_58;
					break;
				case 1:
					empires = (std::vector< long >*)&m_68;
					break;
			}
			if( empires != 0 && (*empires)[empire] == -1 )
			{
				(*empires)[empire] = empire;
				tEmpireEconomicStatus status( empire, 0, 0.0f );
				tStatuses& all = (tStatuses&)*(tAccessPointer< int, int >&)statuses;
				( (fn_005bc2a0_vector&)all ).FUN_005bc2a0( (fn_005bc2cd_elem*)all.end(), (const fn_005bc2cd_elem&)status );
			}
		}
	}

	tDistanceToEmpireBase* status;
	int rank;
	for( status = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(), rank = 1; status != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end(); ++status, ++rank )
	{
		int empire = status->dc_GetEmpire();
		statusOf[empire] = status;
		empireAt[rank] = empire;
		rankOf[empire] = rank;
		status->fn_005b64f9( 0 );
	}

	for( hex = m_30.begin(); hex != m_30.end(); ++hex )
	{
		for( std::map< int32, float >::iterator it = hex->fn_0053a2fc().begin(); it != hex->fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
		{
			int empire = *(const int32*)&it->second;
			tDistanceToEmpireBase* owner = statusOf[empire];
			if( owner != 0 )
			{
				long points = hex->fn_0053a37c();
				owner->fn_005b64f9( owner->fn_005b64dc() + points );
			}
			else
			{
				nLog::error << "tMapCtlrS::UpdateEmpireEconomicStatus(): Tried to modify an empire that does not exist, the empire was: " << empire << nLog::report;
			}
		}
	}

	long most = 0;
	for( status = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(); status != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end(); ++status )
	{
		long points = status->fn_005b64dc();
		if( points > most )
		{
			most = points;
		}
	}
	for( status = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(); status != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end(); ++status )
	{
		status->fn_005b64bb( (float)status->fn_005b64dc() / (float)most );
	}

	std::sort( (tEmpireEconomicStatus*)( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(), (tEmpireEconomicStatus*)( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end() );

	if( m_64d )
	{
		m_64d = false;
	}
	else
	{
		for( status = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(), rank = 1; status != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end(); ++status, ++rank )
		{
			int empire = status->dc_GetEmpire();
			if( ( (std::map<int, long>&)empireAt )[rank] != empire )
			{
				fn_005a616c_class().fn_005a61c0(
					NEWS_TEXTS->fn_005be645( fn_005bac96( empire ), rank, ( (fn_005bbfb1_owner&)rankOf ).fn_005bbfb1( empire ) ),
					1, 3, 3, 0 );
			}
		}
	}

	tDistanceToEmpireBase* first;
	tDistanceToEmpireBase* second;
	tDistanceToEmpireBase* third = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin();
	first = third;
	second = third++;
	if( first->fn_005b64dc() > second->fn_005b64dc() + third->fn_005b64dc() )
	{
		fn_005a616c_class().fn_005a61c0(
			NEWS_TEXTS->fn_005be45b( fn_005bac96( first->dc_GetEmpire() ), fn_005bac96( second->dc_GetEmpire() ), fn_005bac96( third->dc_GetEmpire() ) ),
			1, 3, 3, 0 );
	}

	statuses.fn_005ab96a();
}

// The reverse iterator's operator*: the element before the pointer.
int __fastcall FUN_005bc012( int* param_1 );

// Gives out the news of each empire's rank and economic points, from the last of the controller's
// economic statuses to the first.
// HYPOTHESIS: the vector's element is tEmpireEconomicStatus, as in 0x005ab700, whose getters are folded
// with tDistanceToEmpireBase's.
// MATCH-ONLY: the casts name the folded callees each by its one symbol.
// FUNCTION: STARFLEETOP 0x005ba488
void tMapCtlrS::fn_005ba488()
{
	typedef std::vector< tDistanceToEmpireBase > tStatuses;

	tOptex::tGuard guard( &m_18 );

	fn_005ab700_pointer locked( this );
	tAccessPointer_005ab93f& statuses = (tAccessPointer_005ab93f&)locked;
	tIdiom idiom;

	tDistanceToEmpireBase* it = ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).end();
	for( int rank = 1; it != ( (tStatuses&)*(tAccessPointer< int, int >&)statuses ).begin(); --it, ++rank )
	{
		fn_005a616c_class().fn_005a61c0(
			NEWS_TEXTS->fn_005be851( fn_005bac96( ( (tDistanceToEmpireBase*)FUN_005bc012( (int*)&it ) )->dc_GetEmpire() ), rank,
				( (tDistanceToEmpireBase*)FUN_005bc012( (int*)&it ) )->fn_005b64dc() ),
			1, 3, 3, 0 );
	}

	statuses.fn_005ab96a();
}

#include "unsorted/fn_005bc2a0_vector.h"
#include "unsorted/fn_005bc2cd_vector.h"
#include "unsorted/tEmpireEconomicStatus.h"

// Starts the economic statuses again: one with zeros for each empire, the neutral one first, then one
// for each entry of the vector at +0x58 that is not -1.
// HYPOTHESIS: the vector's element is tEmpireEconomicStatus, as in 0x005ab700.
// MATCH-ONLY: the casts name the vector's functions and the folded operator* each by its one symbol.
// FUNCTION: STARFLEETOP 0x005ba598
void tMapCtlrS::fn_005ba598()
{
	typedef std::vector< tEmpireEconomicStatus > tStatuses;

	tOptex::tGuard guard( &m_18 );

	fn_005ab700_pointer locked( this );
	tAccessPointer_005ab93f& statuses = (tAccessPointer_005ab93f&)locked;

	tStatuses& old = (tStatuses&)*(tAccessPointer< int, int >&)statuses;
	( (fn_005bc2cd_vector&)old ).FUN_005bc2cd( (fn_005bc2cd_elem*)old.begin(), (fn_005bc2cd_elem*)old.end() );

	tEmpireEconomicStatus neutral( 23, 0, 0.0f );
	tStatuses& cleared = (tStatuses&)*(tAccessPointer< int, int >&)statuses;
	( (fn_005bc2a0_vector&)cleared ).FUN_005bc2a0( (fn_005bc2cd_elem*)cleared.end(), (const fn_005bc2cd_elem&)neutral );

	long empire;
	for( empire = 16; empire <= 17; ++empire )
	{
		tEmpireEconomicStatus status( empire, 0, 0.0f );
		( (fn_005bc2a0_vector&)*(tAccessPointer< int, int >&)statuses ).fn_005bbebb( (const fn_005bc2cd_elem&)status );
	}
	for( empire = 0; empire <= 7; ++empire )
	{
		tEmpireEconomicStatus status( empire, 0, 0.0f );
		( (fn_005bc2a0_vector&)*(tAccessPointer< int, int >&)statuses ).fn_005bbebb( (const fn_005bc2cd_elem&)status );
	}
	for( empire = 8; empire <= 15; ++empire )
	{
		tEmpireEconomicStatus status( empire, 0, 0.0f );
		( (fn_005bc2a0_vector&)*(tAccessPointer< int, int >&)statuses ).fn_005bbebb( (const fn_005bc2cd_elem&)status );
	}

	for( int i = 0; i < 25; ++i )
	{
		long value = ( (std::vector< long >&)m_58 )[i];
		if( value != -1 )
		{
			tEmpireEconomicStatus status( value, 0, 0.0f );
			( (fn_005bc2a0_vector&)*(tAccessPointer< int, int >&)statuses ).fn_005bbebb( (const fn_005bc2cd_elem&)status );
		}
	}

	statuses.fn_005ab96a();
	fn_005b9f79();
}

#include "unsorted/fn_00402d77_Obj.h"
#include "unsorted/fn_00404044_Vector.h"

// Gives out the news of each empire's allies, those it has a tension of at most the low number with,
// and of its enemies, those with at least the high one.
// MATCH-ONLY: the casts name the string vector's erase (0x00404044) and push_back (0x00402d77) as they
// are claimed.
// FUNCTION: STARFLEETOP 0x005ba77c
void tMapCtlrS::fn_005ba77c( float low, float high )
{
	typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector > tVectors;
	typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector::tPoliticalTension > tTensions;

	tOptex::tGuard guard( &m_18 );

	std::vector< std::string > allies;
	std::vector< std::string > enemies;
	std::string empire;

	for( tVectors::iterator it = m_574.field_0x48.begin(); it != m_574.field_0x48.end(); ++it )
	{
		( (fn_00404044_Vector*)&allies )->fn_00404044( allies.begin(), allies.end() );
		( (fn_00404044_Vector*)&enemies )->fn_00404044( enemies.begin(), enemies.end() );

		for( tTensions::iterator tension = it->field_0x10.begin(); tension != it->field_0x10.end(); ++tension )
		{
			if( it->field_0xc != tension->field_0xc && (int32)it->field_0xc >= 0 && (int32)it->field_0xc < 16 &&
				(int32)tension->field_0xc >= 0 && (int32)tension->field_0xc < 16 )
			{
				if( tension->field_0x14 <= low )
				{
					( (fn_00402d77_Obj*)&allies )->fn_00402d77( fn_005bac96( tension->field_0xc ) );
				}
				if( tension->field_0x14 >= high )
				{
					( (fn_00402d77_Obj*)&enemies )->fn_00402d77( fn_005bac96( tension->field_0xc ) );
				}
			}
		}

		if( allies.size() != 0 || enemies.size() != 0 )
		{
			empire = fn_005bac96( it->field_0xc );
		}
		if( allies.size() != 0 )
		{
			fn_005a616c_class().fn_005a61c0( NEWS_TEXTS->fn_005bd853( empire, allies ), 1, 3, 3, 0 );
		}
		if( enemies.size() != 0 )
		{
			fn_005a616c_class().fn_005a61c0( NEWS_TEXTS->fn_005bda5c( empire, enemies ), 1, 3, 3, 0 );
		}
	}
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
