// Unit:      unsorted/fn_0061A000.cpp
// Functions: 0x0061a550 to 0x0061a6f0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <malloc.h>

#define XTREE_OUT_OF_LINE_ERASE	// MATCH-ONLY: the single-element erase (0x00612e70) is called, never emitted here
#define fn_006141b0_class_RECORD	// MATCH-ONLY: for 0x0061a6f0
#include "unsorted/fn_0060fd00_tree.h"
#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: for 0x0061a6f0
#define fn_00612a20_class_CONSTRUCTOR	// MATCH-ONLY: for 0x0061a6f0
#define fn_00612a20_class_INLINE_DESTRUCTOR	// MATCH-ONLY: for 0x0061a6f0
#include "unsorted/fn_00612a20_class.h"
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00610860_Object.h"
#include "unsorted/fn_00613f80_Target.h"
#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00616d30_Data.h"
#include "unsorted/fn_00619b50_Error.h"
#include "unsorted/fn_00672780_tree.h"
#include <dplay.h>

void fn_006123b0( const char* pText );

// The thread that waits for DirectPlay's messages, until the second event ends it.
// HYPOTHESIS: agrees with the original up to 0x0061a5e2; the code after the catch handler, which
// the function list has as 0x0061a5e2, 0x0061a5e8 and 0x0061a5f2, is not compared.
// FUNCTION: STARFLEETOP 0x0061a550
unsigned long __stdcall fn_0061a550( void* pArg )
{
	fn_00616000_DirectPlayHolder* pHolder = (fn_00616000_DirectPlayHolder*)pArg;
	HANDLE events[2];
	events[0] = pHolder->f15c;
	events[1] = pHolder->f160;
	try
	{
		while ( WaitForMultipleObjects( 2, events, FALSE, INFINITE ) == WAIT_OBJECT_0 )
			pHolder->fn_0061a610();
		if ( GetLastError() != 0 )
			throw fn_00619b50_Error( "Fail to wait receive thread", fn_00619a20_Context() );
	}
	// HYPOTHESIS: the caught type; the frame has room for a reference that the handler never reads.
	catch ( fn_00619b50_Error& e )
	{
		ExitThread( 0 );
		return 0;
	}
	ExitThread( 0 );
	return 0;
}

// Receives every waiting message, in a buffer that grows to the largest.
// FUNCTION: STARFLEETOP 0x0061a610
void fn_00616000_DirectPlayHolder::fn_0061a610()
{
	unsigned long size = fA8;
	long from;
	long to;
	for ( ;; )
	{
		long hr = fDirectPlayObject->Receive( &from, &to, 1, fAC, &size );
		if ( hr == 0x8877001e )
		{
			if ( fAC == 0 )
			{
				fAC = malloc( size );
				if ( fAC == 0 )
					break;
			}
			else
			{
				operator delete( fAC );
				fAC = malloc( size );
				if ( fAC == 0 )
					break;
			}
			fA8 = size;
		}
		else if ( hr == 0 )
		{
			void* pData = fAC;
			if ( from == 0 )
				fn_0061a6f0( pData );
			else
				fn_0061b050( pData, from, to, size );
		}
		else
			return;
	}
	fn_006123b0( "mReceiveMessages():Couldn't allocate memory.\n" );
}

// HYPOTHESIS: the map at +0x11c, whose key is a player's id.
// MATCH-ONLY: the library's erase of a key, on the tree whose erase (0x00612e70) the original
// shares; the upper bound is 0x006727b0, the _Erase 0x006138b0, the increment of the range erase
// 0x00613c70, and the count's increment is expanded.
class fn_0061a6f0_map : public fn_0060fd00_imp
{
public:
	class walker : public fn_0060fd00_imp::iterator
	{
	public:
		walker( const fn_0060fd00_imp::iterator& other ) : fn_0060fd00_imp::iterator( other ) {}
		__forceinline void	next()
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
	};
	friend class walker;

	__forceinline iterator	lower( const unsigned long& key )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		while ( _X != _Nil )
			if ( ( (fn_00672780_node *)_X )->m0c < key )
				_X = _Right( _X );
			else
				_Y = _X, _X = _Left( _X );
		return iterator( _Y );
	}
	__forceinline iterator	upper( const unsigned long& key )
	{
		return iterator( (_Nodeptr)( (fn_00672780_tree *)this )->fn_006727b0( key ) );
	}
	static __forceinline iterator	postInc( iterator& it )
	{
		iterator _Tmp = it;
		( (fn_00613c70_tree::iterator *)&it )->_Inc();
		return _Tmp;
	}
	__forceinline void	eraseNodes( _Nodeptr _X )
	{
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_0060ff40_map *)this )->fn_006138b0( _Right( _Y ) );
			_Y = _Left( _Y );
			_Freenode( _X );
		}
	}
	__forceinline iterator	eraseRange( iterator _F, iterator _L )
	{
		if ( size() == 0 || _F != begin() || _L != end() )
		{
			while ( _F != _L )
				erase( postInc( _F ) );
			return _F;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return begin();
		}
	}
	__forceinline size_type	eraseKey( const unsigned long& key )
	{
		iterator last = upper( key );
		iterator first = lower( key );
		size_type _N = 0;
		for ( walker _F = first; _F != last; _F.next() )
			++_N;
		eraseRange( first, last );
		return _N;
	}
};

// MATCH-ONLY: the insert the original calls for the maps at +0x80 and +0x11c (0x0061b7f0), under the
// type 0x00615140 calls it with, declared so that VC6 calls it and emits no copy.
typedef std::map<long, fn_006141b0_class *>::_Imp fn_0061b7f0_tree;
template<> fn_0061b7f0_tree::_Pairib fn_0061b7f0_tree::insert( const value_type& _V );

// HYPOTHESIS: the map at +0x11c holds a number for each player, by its id.
// MATCH-ONLY: map's operator[], written on that insert. The key has the type of the member it is
// read from in each of the two maps: a conversion changes the registers of 0x0061a6f0.
class fn_0061a6f0_numbers : public std::map<unsigned long, unsigned long>::_Imp
{
public:
	__forceinline fn_0061b7f0_tree::_Pairib	insertValue( const value_type& value )
	{
		return ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
	}
	__forceinline unsigned long&	operator[]( const unsigned long& key )
	{
		return ( **(iterator *)&insertValue( value_type( key, (unsigned long)0 ) ).first ).second;
	}
};

// HYPOTHESIS: the map at +0x80 holds a record for each player, by its id.
class fn_0061a6f0_records : public std::map<int, fn_006141b0_class *>::_Imp
{
public:
	__forceinline fn_0061b7f0_tree::_Pairib	insertValue( const value_type& value )
	{
		return ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
	}
	__forceinline fn_006141b0_class*&	operator[]( const int& key )
	{
		return ( **(iterator *)&insertValue( value_type( key, (fn_006141b0_class *)0 ) ).first ).second;
	}
};

// Handles a message from the system: a player who came or left, a new host, a lost session, a new
// session description or a player's data.
// HYPOTHESIS: every byte agrees; only the names of two callees differ: the stack probe 0x007363f0,
// which _alloca calls as __alloca_probe and the symbol table has as __chkstk, and the map's _Erase
// 0x006138b0, claimed as fn_006138b0, where a library match names it _Erase.
// FUNCTION: STARFLEETOP 0x0061a6f0
void fn_00616000_DirectPlayHolder::fn_0061a6f0( void* pData )
{
	fn_0060f950_Object* self = (fn_0060f950_Object *)this;
	switch ( ( (DPMSG_GENERIC *)pData )->dwType )
	{
	case DPSYS_CREATEPLAYERORGROUP:
		{
			DPMSG_CREATEPLAYERORGROUP* pMsg = (DPMSG_CREATEPLAYERORGROUP *)pData;
			if ( pMsg->dwPlayerType == DPPLAYERTYPE_PLAYER && self->field_bc )
			{
				g_00c3b62c->fn_006143c0( self->field_d8.m00, pMsg->dpId, 10 );
				self->field_130 = true;
				self->field_134 = 0;
				EnterCriticalSection( &self->field_198 );
				( *(fn_0061a6f0_numbers *)&self->field_11c )[ pMsg->dpId ] = 0;
				LeaveCriticalSection( &self->field_198 );
				fn_006141b0_class_record* pInfo = (fn_006141b0_class_record *)pMsg->lpData;
				if ( pInfo->m00 == 0 )
					fn_00616d30( pMsg->dpId, (fn_00616d30_Data *)pInfo );
				const char* pName = pMsg->dpnName.lpszShortNameA;
				fn_006141b0_class* record = new fn_006141b0_class;
				record->m00 = pMsg->dpId;
				record->m04.fn_0060f810( pMsg->dpnName.lpszShortNameA );
				record->m10.fn_0060f810( pMsg->dpnName.lpszLongNameA );
				record->m20.m00 = pInfo->m00;
				record->m20.m04 = pInfo->m04;
				// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
				*(CryptoPP::Integer *)&record->m20.m08 = *(const CryptoPP::Integer *)&pInfo->m08;
				record->m20.m18 = pInfo->m18;
				record->m20.m14 = pInfo->m14;
				EnterCriticalSection( &self->field_180 );
				( *(fn_0061a6f0_records *)&self->field_80 )[ record->m00 ] = record;
				LeaveCriticalSection( &self->field_180 );
				( (fn_00610860_Object *)self->field_bc )->v1( 0x1388, &fn_00612a20_class( pMsg->dpId, pName, pInfo->m08,
					pInfo->m14, pInfo->m18, pInfo->m00, pInfo->m04, fn_00432c88_Object( fn_kInlineTwin ), 0, 0, 0 ) );
			}
		}
		break;
	case DPSYS_SETSESSIONDESC:
		{
			DPMSG_SETSESSIONDESC* pMsg = (DPMSG_SETSESSIONDESC *)pData;
			if ( self->field_bc && self->field_08.m_0 == pMsg->dpDesc.guidInstance )
				( (fn_00610860_Object *)self->field_bc )->v2( 0x13ee, &fn_0060f640_str( pMsg->dpDesc.lpszSessionNameA ), pMsg->dpDesc.dwFlags, &self->field_08.m_0 );
		}
		break;
	case DPSYS_DESTROYPLAYERORGROUP:
		{
			DPMSG_DESTROYPLAYERORGROUP* pMsg = (DPMSG_DESTROYPLAYERORGROUP *)pData;
			if ( pMsg->dwPlayerType == DPPLAYERTYPE_PLAYER && self->field_bc )
			{
				fn_006141b0_class_record* pInfo = (fn_006141b0_class_record *)pMsg->lpRemoteData;
				const char* pName = pMsg->dpnName.lpszShortNameA;
				( (fn_00610860_Object *)self->field_bc )->v1( 0x1389, &fn_00612a20_class( pMsg->dpId, pName, pInfo->m08,
					pInfo->m14, pInfo->m18, pInfo->m00, pInfo->m04, fn_00432c88_Object( fn_kInlineTwin ), 0, 0, 0 ) );
				if ( self->field_40 == 3 && !( pMsg->dwFlags & 0x200 ) )
					( (fn_00610860_Object *)self->field_bc )->v3( 0x1451 );
				EnterCriticalSection( &self->field_198 );
				( (fn_0061a6f0_map *)&self->field_11c )->eraseKey( pMsg->dpId );
				LeaveCriticalSection( &self->field_198 );
			}
		}
		break;
	case DPSYS_HOST:
		if ( self->field_bc )
		{
			fn_00613f80_Target desc;
			fn_00616540( &desc );
			fn_0060f640_str name( desc.m30 );
			( (fn_00610860_Object *)self->field_bc )->v2( 0x13ef, &name, desc.m04, &self->field_08.m_0 );
		}
		break;
	case DPSYS_SESSIONLOST:
		if ( self->field_bc )
		{
			fn_00613f80_Target desc;
			fn_00616540( &desc );
			fn_0060f640_str name( desc.m30 );
			( (fn_00610860_Object *)self->field_bc )->v2( 0x13ed, &name, desc.m04, &self->field_08.m_0 );
		}
		break;
	case DPSYS_SETPLAYERORGROUPDATA:
		{
			DPMSG_SETPLAYERORGROUPDATA* pMsg = (DPMSG_SETPLAYERORGROUPDATA *)pData;
			if ( pMsg->dwPlayerType == DPPLAYERTYPE_PLAYER )
			{
				void* pCopy = _alloca( pMsg->dwDataSize );
				memcpy( pCopy, pMsg->lpData, pMsg->dwDataSize );
			}
		}
		break;
	case 10:	// HYPOTHESIS: a number dplay.h does not name
		{
			fn_0060f640_str a;
			fn_0060f640_str b;
			fn_0060f640_str c;
			bool d;
			self->fn_vtbl_58( &a, &b, &c, &d, 6 );
		}
		break;
	}
}
