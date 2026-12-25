//	unsorted/fn_005A1231.cpp
//
//	Functions of the page at 0x005a1000, original file unknown.

#include <map>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005a211e_Iterator.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h"
#include "unsorted/nStoredProcedureArguments__tKillShipsRequest.h"
#include "unsorted/nStoredProcedureArguments__tMissionMatchEvent.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"	// tSpecEntry, whose name 0x0055d2b3 has

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// HYPOTHESIS: the map is std::map<long, tShip>, whose operator[] is 0x005a1a01 (two
// temporaries to unwind, as that function has two funclets). The key type is not recovered.
typedef std::map<long, tShip>::_Imp fn_005a1a83_tree;

// MATCH-ONLY: the destructor below calls the range erase specialized after it.
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _F, iterator _L );
// MATCH-ONLY: the constructor below calls the _Init specialized at the end of the unit.
template<> void fn_005a1a83_tree::_Init();
// MATCH-ONLY: operator[] calls the insert, and the insert the node insert, specialized below.
template<> fn_005a1a83_tree::_Pairib fn_005a1a83_tree::insert( const value_type& _V );
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );

// The construct helper of the tree's value is defined in unsorted/fn_005A2000.cpp.
struct fn_005a2162_value;
void fn_005a2162( fn_005a2162_value *p, const fn_005a2162_value &v );

#include "unsorted/fn_0048350d_Elem.h"

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for message 7, the answer to the ships killed: tells the players about the team's
// position and its character.
// HYPOTHESIS: fn_00538c01_owner is the placeholder class of the position 0x005cbff6 is given.
// FUNCTION: STARFLEETOP 0x005a1231
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a1231( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tKillShipsRequest::tKillShipsResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	tNotifierAgent notifier;
	notifier.fn_005cbff6( (const fn_00538c01_owner*)&field_68 );
	notifier.fn_005cbbf9( field_44 );
}

// The callback for message 10, the answer to the character killed: tells the players about it.
// MATCH-ONLY: the exe folds the getter of the response's identifiers (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1); the casts call it under that name.
// FUNCTION: STARFLEETOP 0x005a12dd
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a12dd( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess && ( (std::vector< nDatabase::tID >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).size() > 0 )
	{
		tNotifierAgent notifier;
		notifier.fn_005cbce6( ( (std::vector< nDatabase::tID >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() )[0] );
		notifier.fn_005cbfb0();
	}
	else
		nLog::error << "Tried to kill somebody, but it didn't work." << nLog::report;
}

// The callback for message 8, the team's character: sets a flag on it and sends it back to be
// written.
// MATCH-ONLY: the exe folds the getter of the response's characters (+0x10) with
// tMetaClientMapQueue::fn_0058c2e1 (0x0058c2e1), and tAsyncProcedure::fn_00719490 with
// tThreadPool::GetThreadCount (0x00719490); the casts call them under those names.
// HYPOTHESIS: fn_005430ad_owner is the placeholder class unsorted/fn_00543000.cpp gives the
// character record.
// FUNCTION: STARFLEETOP 0x005a13cb
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a13cb( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	std::vector< tServCharacter >& characters = (std::vector< tServCharacter >&)( (tMetaClientMapQueue&)response ).fn_0058c2e1();
	if( characters.size() == 0 )
	{
		nLog::error << "Tried to get a character for update, but did'nt get back any characters" << nLog::report;
		throw;
	}
	if( characters.size() > 1 )
	{
		nLog::error << "Tried to get a character for update, but got too many characters back" << nLog::report;
		throw;
	}
	fn_005430ad_owner* character = (fn_005430ad_owner*)&characters[0];
	if( character->GetID() != field_44 )
	{
		nLog::error << "Tried to get a character for update, but got the wrong one" << nLog::report;
		throw;
	}
	character->fn_00543bc3( true );

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ) );
	request.fn_00553ba5( characters );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 0xa, &request );
}

// The callback for message 9, the answer to the character written back: goes on with the ships
// left in field_90 and asks the map to assign the character's combat damage prestige.
// MATCH-ONLY: the exe folds the getter of the response's characters (+0x20) with
// tSpecEntry::fn_0055d2b3 (0x0055d2b3); the cast calls it under that name.
// FUNCTION: STARFLEETOP 0x005a1576
void nAsyncScoreProcedures::tPostMissionTeamUpdate::fn_005a1576( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		if( field_90.size() != 0 )
			fn_005a0383();

		tServCharacter& character = ( (std::vector< tServCharacter >&)( (tSpecEntry&)response ).fn_0055d2b3() )[0];
		if( character.GetID() != field_44 )
		{
			nLog::error << "Came back with a success, but the character vector is wrong" << nLog::report;
			throw;
		}

		{
			nStoredProcedureArguments::tRequestAssignCombatDamagePrestige request( character.GetID() );
			field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x16, &request );
		}
		vfunction3();
	}
	else
	{
		nLog::error << "Tried to update a character, but failed" << nLog::report;
		throw;
	}
}

// Slot 4: sends the event about the character's mission, unless field_54 is set.
// HYPOTHESIS: the meaning of the event's value 3 is not known.
// FUNCTION: STARFLEETOP 0x005a16d9
void nAsyncScoreProcedures::tPostMissionTeamUpdate::vfunction5()
{
	if( !field_54 )
	{
		nStoredProcedureArguments::tMissionMatchEvent event( field_44, 3 );
		field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 2, &event );
	}
}

// HYPOTHESIS: the range insert of the ship vector of unsorted/fn_00483000.cpp.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x005a176e
template<>
void std::vector< fn_0048350d_Elem >::insert( iterator pos, const_iterator first, const_iterator last )
{
	unsigned int m = 0;
	std::_Distance( first, last, m );
	if( (unsigned int)( _End - _Last ) < m )
	{
		unsigned int n = size() + ( m < size() ? size() : m );
		fn_0048350d_Elem *s = allocator.allocate( n, (void *)0 );
		fn_0048350d_Elem *q = _Ucopy( _First, pos, s );
		q = _Ucopy( first, last, q );
		_Ucopy( pos, _Last, q );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = s + n;
		_Last = s + size() + m;
		_First = s;
	}
	else if( (unsigned int)( _Last - pos ) < m )
	{
		_Ucopy( pos, _Last, pos + m );
		_Ucopy( first + ( _Last - pos ), last, _Last );
		std::copy( first, first + ( _Last - pos ), pos );
		_Last += m;
	}
	else if( 0 < m )
	{
		_Ucopy( _Last - m, _Last, _Last );
		std::copy_backward( pos, _Last - m, _Last );
		std::copy( first, last, pos );
		_Last += m;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_005a176e_use( std::vector< fn_0048350d_Elem >& v, const fn_0048350d_Elem* first, const fn_0048350d_Elem* last )
{
	void (std::vector< fn_0048350d_Elem >::*range_insert)( fn_0048350d_Elem*, const fn_0048350d_Elem*, const fn_0048350d_Elem* ) = &std::vector< fn_0048350d_Elem >::insert;
	(v.*range_insert)( v.end(), first, last );
}

// MATCH-ONLY: the explicit specialization carries the library template's body so the claim
// has a line of its own.
// FUNCTION: STARFLEETOP 0x005a1a01
template<>
tShip& std::map<long, tShip>::operator[]( const long& _Kv )
{
	_Imp::_Pairib _Ans = _Tr.insert( value_type( _Kv, tShip() ) );
	iterator _P = _Pairib( _Ans.first, _Ans.second ).first;
	return ( (*_P).second );
}

// The game's out-of-line copies of the tree's members.
// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit.
// FUNCTION: STARFLEETOP 0x005a1a83
template<> fn_005a1a83_tree::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// The destructor of the map's value, a key of 4 bytes and a tShip; the compiler generates it.
// FUNCTION: STARFLEETOP 0x005a1abb ??1?$pair@$$CBJVtShip@@@std@@QAE@XZ

// FUNCTION: STARFLEETOP 0x005a1ac3
template<> fn_005a1a83_tree::_Tree( const std::less<long>& _Parg, bool _Marg, const std::allocator<tShip>& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: the range erase calls the increment and the single-element erase specialized below.
template<> void fn_005a1a83_tree::iterator::_Inc();
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _P );

// MATCH-ONLY: the library's range erase, written as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x005a1ae9
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// FUNCTION: STARFLEETOP 0x005a1b5d
template<> void fn_005a1a83_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// MATCH-ONLY: the library's insert, written as a specialization so the copy's body sits here; the
// cast calls the iterator's decrement under the name 0x005a211e is claimed with.
// HYPOTHESIS: the original's map orders its keys with std::greater<long>, as this insert and the
// node insert 0x005a1fac compare them; the casts of key_compare keep the tree's claimed names.
// FUNCTION: STARFLEETOP 0x005a1b95
template<> fn_005a1a83_tree::_Pairib fn_005a1a83_tree::insert( const value_type& _V )
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	bool _Ans = true;
	while ( _X != _Nil )
	{
		_Y = _X;
		_Ans = ( (const std::greater<long>&)key_compare )( _Kfn()( _V ), _Key( _X ) );
		_X = _Ans ? _Left( _X ) : _Right( _X );
	}
	if ( _Multi )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	iterator _P = iterator( _Y );
	if ( !_Ans )
		;
	else if ( _P == begin() )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	else
		( (fn_005a211e_Iterator&)_P ).fn_005a211e();
	if ( ( (const std::greater<long>&)key_compare )( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
		return ( _Pairib( _Insert( _X, _Y, _V ), true ) );
	return ( _Pairib( _P, false ) );
}

// MATCH-ONLY: the library's single-element erase, written as a specialization so the copy's body
// sits here. 0x00556fd0 and 0x00558526 are the rotations.
// FUNCTION: STARFLEETOP 0x005a1c30
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		for ( ; _X != _Root() && _Color( _X ) == _Black; _X = _Parent( _X ) )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					continue;
				}
				else if ( _Color( _Right( _W ) ) == _Black )
				{
					_Color( _Left( _W ) ) = _Black;
					_Color( _W ) = _Red;
					_Rrotate( _W );
					_W = _Right( _Parent( _X ) );
				}
				_Color( _W ) = _Color( _Parent( _X ) );
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Right( _W ) ) = _Black;
				_Lrotate( _Parent( _X ) );
				break;
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					continue;
				}
				else if ( _Color( _Left( _W ) ) == _Black )
				{
					_Color( _Right( _W ) ) = _Black;
					_Color( _W ) = _Red;
					_Lrotate( _W );
					_W = _Left( _Parent( _X ) );
				}
				_Color( _W ) = _Color( _Parent( _X ) );
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Left( _W ) ) = _Black;
				_Rrotate( _Parent( _X ) );
				break;
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x005a1f12
template<> void fn_005a1a83_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// MATCH-ONLY: the library's _Init, written as a specialization so the copy's body sits here.
// FUNCTION: STARFLEETOP 0x005a1f4a
template<> void fn_005a1a83_tree::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: the library's node insert, written as a specialization so the copy's body sits here;
// the casts call the value's construct helper under the name 0x005a2162 is claimed with.
// 0x00556fd0 and 0x00558526 are the rotations.
// FUNCTION: STARFLEETOP 0x005a1fac
template<> fn_005a1a83_tree::iterator fn_005a1a83_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	fn_005a2162( (fn_005a2162_value*)&_Value( _Z ), (const fn_005a2162_value&)_V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || ( (const std::greater<long>&)key_compare )( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

template class std::map<long, tShip>;
// MATCH-ONLY: instantiating the tree too keeps an out-of-line copy of its constructor, which
// the map's constructor otherwise absorbs.
template class std::_Tree<long, std::pair<const long, tShip>, std::map<long, tShip>::_Kfn, std::less<long>, std::allocator<tShip> >;
