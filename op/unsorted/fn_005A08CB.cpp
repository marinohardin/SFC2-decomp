// Unit:      unsorted/fn_005A08CB.cpp
// Functions: 0x005a08cb to 0x005a0dc9, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_0054626d.h"
#include "unsorted/c_0054628e.h"
#include "unsorted/c_00546337.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_0048350d_Elem.h"
#include "unsorted/fn_0055e87b_owner.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tRequestRemoveBase.h"
#include "unsorted/nStoredProcedureArguments__tUpdateShipsRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor (0x0048333e), the assignment (0x0045d001) and
// the range insert (0x005a176e) are called out of line.
template<> std::vector< tShip >::~vector();
template<>
std::vector< tShip >& std::vector< tShip >::operator=( const std::vector< tShip >& _X );
template<>
void std::vector< fn_0048350d_Elem >::insert( iterator pos, const_iterator first, const_iterator last );

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

// MATCH-ONLY: declared only, so that the members of the map of ships are called out of line; they
// are specialized in unsorted/fn_005A1231.cpp.
typedef std::map< long, tShip >::_Imp fn_005a1a83_tree;
template<> tShip& std::map< long, tShip >::operator[]( const long& _Kv );
template<> fn_005a1a83_tree::_Tree( const std::less< long >& _Parg, bool _Marg, const std::allocator< tShip >& _Al );
template<> fn_005a1a83_tree::~_Tree();
template<> void fn_005a1a83_tree::iterator::_Inc();
#include "unsorted/fn_005a1b95_insert.h"
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _P );
extern template class std::_Tree< long, std::pair< const long, tShip >, std::map< long, tShip >::_Kfn, std::less< long >, std::allocator< tShip > >;

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

int __stdcall fn_00450eed( int param_1 );

c_005cf073_Object* fn_005b6e73();
long __stdcall fn_005b6edd( long classType );

// HYPOTHESIS: the class is not identified; 0x005a08cb keeps its this for 0x005a08f2. The element
// is taken to be tShip from its 0x434-byte stride. The switch at +0x1c and the position at +0x68
// are where nAsyncScoreProcedures::tPostMissionTeamUpdate has them, so it is probably that class.
class fn_005a08cb_owner
{
public:
	void fn_005a08cb( const std::vector< tShip >& ships );
	void fn_005a08f2( const tShip& ship );

	int8u field_00[0x1c];
	nSwitch::tSwitch* field_1c;
	int8u field_20[0x48];
	tCompressedPosition field_68;
};

// FUNCTION: STARFLEETOP 0x005a08cb
void fn_005a08cb_owner::fn_005a08cb( const std::vector< tShip >& ships )
{
	for( std::vector< tShip >::const_iterator it = ships.begin(); it != ships.end(); ++it )
		fn_005a08f2( *it );
}

// Sends the request to remove a base when the ship is one.
// MATCH-ONLY: the original calls 0x005b6edd as a member of the object 0x005b6e73 returns (it sets
// ecx), but it is claimed as a free __stdcall function; the union calls it under that name. The
// casts call 0x0054628e and 0x00546264 on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005a08f2
void fn_005a08cb_owner::fn_005a08f2( const tShip& ship )
{
	union
	{
		long (__stdcall* function)( long );
		long (c_005cf073_Object::*member)( long );
	} classFlag;
	classFlag.function = fn_005b6edd;
	int32u owner = ( (c_0054628e*)&ship )->fn_0054628e();
	if( (int8u)( (c_00546027*)&ship )->fn_00546264() )
	{
		int32u flag = ( fn_005b6e73()->*classFlag.member )( ship.fn_00546292() );
		nStoredProcedureArguments::tRequestRemoveBase request( field_68, flag, owner );
		field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d30c2().Get(), 5, &request );
	}
}

// HYPOTHESIS: 0x005a0b3f calls it on its own this, so the class is probably
// nAsyncScoreProcedures::tPostMissionTeamUpdate, whose flag field_7d this is.
class fn_005a0994_owner
{
public:
	void fn_005a0994( c_0054626d* object );

	char field_00[0x7d];
	bool field_7d;
};

// FUNCTION: STARFLEETOP 0x005a0994
void fn_005a0994_owner::fn_005a0994( c_0054626d* object )
{
	if( object->fn_0054626d() )
		field_7d = true;
}

// The callback for the request to update a team after its mission: keeps the request's values and
// asks for the ships the team has in the database.
// MATCH-ONLY: the getters of the request (+0x18, +0x28, +0x2c, +0x3c) and of the ships request
// (+0x18) are folded with other classes', and tAsyncProcedure::fn_00719490 with
// tThreadPool::GetThreadCount (0x00719490); the casts call them under those names.
// FUNCTION: STARFLEETOP 0x005a09ac
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a09ac( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tRequestPostMissionTeamUpdate request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	field_44 = (const nDatabase::tID&)( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877();
	field_54 = ( (nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e896();
	field_58 = ( (fn_0055e87b_owner&)request ).fn_0055e87b();
	field_68 = (const tCompressedPosition&)( (fn_0055e87b_owner&)request ).fn_0055e89a();
	if( !field_54 )
		fn_005a05e4( field_58 );

	nStoredProcedureArguments::tGetShipsRequest shipsRequest( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ) );
	for( std::vector< tShip >::iterator it = field_58.begin(); it != field_58.end(); ++it )
		const_cast< std::vector< nDatabase::tID >& >( ( (nStoredProcedureArguments::tGetCharactersRequest&)shipsRequest ).fn_0055e877() ).push_back( it->GetID() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 6, &shipsRequest );
}

// The callback for the team's ships: brings each up to date from the ship the mission returned and
// sends the ships back to the database.
// MATCH-ONLY: the exe folds the getter of the response's ships (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1), and the members of tShip and of its vector are
// claimed on stand-ins; the casts call them under those names. 0x00450eed is claimed as a free
// __stdcall function, but the original sets ecx for it; the union calls it under that name.
// FUNCTION: STARFLEETOP 0x005a0b3f
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a0b3f( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();
	for( std::vector< tShip >::iterator it = ( (std::vector< tShip >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).begin(); it != ( (std::vector< tShip >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).end(); ++it )
	{
		tShip ship( *it );
		for( std::vector< tShip >::iterator returned = field_58.begin(); returned != field_58.end(); ++returned )
		{
			if( returned->GetID() == it->GetID() )
			{
				const tDamageState& damage = *(const tDamageState*)( (c_00546027*)&*returned )->fn_005462de();
				if( damage.field_0x25[14] == 0 )
				{
					if( ( (c_0054626d*)&ship )->fn_0054626d() )
					{
						( (fn_005a0994_owner*)this )->fn_005a0994( (c_0054626d*)&ship );
						( (fn_00483376_owner*)&field_80 )->fn_00483376( (int)&ship );
					}
					else
						( (fn_00483376_owner*)&field_90 )->fn_00483376( (int)&ship );
				}
				else
				{
					union
					{
						int (__stdcall* function)( int );
						bool (tDamageState::*member)( const tDamageState& ) const;
					} differs;
					differs.function = ::fn_00450eed;
					if( ( damage.*differs.member )( *(const tDamageState*)( (c_00546027*)&ship )->fn_005462de() ) )
					{
						( (c_00546337*)&ship )->fn_00546337( (const c_00546337_arg&)damage );
						field_7c = true;
					}
					( (c_00546027*)&ship )->fn_00546492( const_cast< c_00427db2& >( ( (c_00546027*)&*returned )->fn_005462e5() ) );
					( (c_00546027*)&*returned )->fn_005462ec();
					( (fn_00483376_owner*)&field_80 )->fn_00483376( (int)&ship );
				}
			}
		}
	}

	fn_005a069d( field_80 );
	fn_005a07b7( field_80 );
	( (fn_005a08cb_owner*)this )->fn_005a08cb( field_90 );

	std::vector< tShip > ships;
	( (std::vector< fn_0048350d_Elem >&)ships ).insert( (fn_0048350d_Elem*)ships.end(), (const fn_0048350d_Elem*)field_90.begin(), (const fn_0048350d_Elem*)field_90.end() );
	( (std::vector< fn_0048350d_Elem >&)ships ).insert( (fn_0048350d_Elem*)ships.end(), (const fn_0048350d_Elem*)field_80.begin(), (const fn_0048350d_Elem*)field_80.end() );
	nStoredProcedureArguments::tUpdateShipsRequest request( (const std::vector< nDatabase::tDatabaseObjectUpdate >&)ships, (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 7, &request );
}

// The callback for message 6, the answer to the ships written back. When field_90 holds every ship
// of the team it asks for the character to be killed (field_54 set), or hands a number of the
// ships taken from the settings to 0x005a04ef; otherwise it goes on with 0x005a0383, or tells the
// players about the character when field_90 is empty.
// MATCH-ONLY: the ship's assignment (0x0045d230) is declared on the stand-in fn_0048350d_Elem, and
// 0x0054628e is claimed on c_0054628e; the casts call them under those names. The exe folds the
// increments of the map's two iterator classes (0x005a1b5d); the cast in the last loop calls it
// under iterator's name, and const_iterator is what the loop's test needs to match.
// FUNCTION: STARFLEETOP 0x005a0dc9
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a0dc9( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateShipsRequest::tUpdateShipsResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		if( field_90.size() == field_58.size() )
		{
			if( field_54 )
			{
				nStoredProcedureArguments::tKillCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ), field_44 );
				fn_00719360( 10 );
				field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x19, &request );
			}
			else
			{
				std::map< long, tShip > ships;
				for( std::vector< tShip >::iterator it = field_90.begin(); it != field_90.end(); ++it )
					(fn_0048350d_Elem&)ships[it->fn_00410223()] = (const fn_0048350d_Elem&)*it;

				long count;
				fn_005d481f()->GetValue( "Ship/AssignShips/NumberOfShipsReplaced", &count );
				count = max( 1, min( field_90.size(), count ) );

				int i = 0;
				for( std::map< long, tShip >::const_iterator ship = ships.begin(); ship != ships.end() && i < count; ++i, ( (fn_005a1a83_tree::iterator*)&ship )->_Inc() )
					fn_005a04ef( (*ship).second.fn_00410223(), ( (c_0054628e&)(*ship).second ).fn_0054628e() );
			}
		}
		else if( field_90.size() != 0 )
			fn_005a0383();
		else
		{
			tNotifierAgent notifier;
			notifier.fn_005cbbf9( field_44 );
		}
	}
	else
	{
		nLog::error << "Tried to update ships, but failed" << nLog::report;
		throw;
	}
}
