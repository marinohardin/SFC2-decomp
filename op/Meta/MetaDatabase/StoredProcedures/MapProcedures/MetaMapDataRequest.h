//	MetaMapDataRequest.h
//
//	The map data request: the hexes of the meta map as the client receives them.
//	Only what the rebuilt functions need is declared yet.
//
#if !defined( MetaMapDataRequest_h )
#define MetaMapDataRequest_h

#pragma once

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tChatChannel.h"
#include <vector>

class tMetaMapHex;

// HYPOTHESIS: kMaxPointValue and kMax8BitNum are named by the assertion strings; their values
// are the constants the original compares with.
const int32 kMaxPointValue = 100;
const int32 kMax8BitNum = 255;

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI. Constructor 0x0054c572, destructor 0x0054c5d2. Size 0x1c from a
	// local in the map initialize procedure.
	// HYPOTHESIS: a request with response like its neighbours; the map initialize procedure
	// builds it with an address, 2, -1 and -1, whose meanings are not recovered.
	class tMetaMapDataRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// 0x0054c544 calls tRequestWithResponse's default constructor (0x00716320) and stores
		// the vftable. 0x0054c572 hands the address and param_2 to the base's second
		// constructor (0x00716370) and stores param_3 and param_4 as bytes at +0x18 and +0x19.
		tMetaMapDataRequest();
		tMetaMapDataRequest( tSmartPtr<tObject_005d3679> address, int32 param_2, int32 param_3, int32 param_4 );
		virtual ~tMetaMapDataRequest();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		class tResponse : public nSwitch::tResponse
		{
		public:
			class tClientHex;

			tResponse( bool param_1 );
			tResponse( int32 param_1, int32 param_2, bool param_3 );
			tResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			void fn_0054c311( tMetaMapHex& hex, int32 maxEconomyValue, int32 maxVictoryValue );
			// HYPOTHESIS: the index of a hex in m_10 from its two coordinates.
			int32 fn_0054c4e3( long param_1, long param_2 );
			// HYPOTHESIS: the hex at two coordinates.
			tClientHex& fn_0054c471( long param_1, long param_2 );
			tClientHex* fn_0054c48b( int32* param_1, int32* param_2 );

#ifndef MAP_DATA_CHANNEL_VECTOR
			std::vector< tClientHex >	m_10;
#else	// MATCH-ONLY: for the unit that expands this class's destructor, see the end of this file
			std::vector< tChatChannel >	m_10;
#endif
			bool	m_20;
			int8u	m_21;
			int8u	m_22;
			int32	m_24;
			int32	m_28;
		};

	protected:
		// HYPOTHESIS: two byte values; StreamIn (0x0054c61e) reads them one byte each.
		int8u field_18;
		int8u field_19;
	};


	// Defined outside tResponse so that the manifest reads a class nested three deep.
	class tMetaMapDataRequest::tResponse::tClientHex : public nDataStore::tStreamable
	{
	public:
		tClientHex();
		tClientHex( tMetaMapHex& hex, int32 maxEconomyValue, int32 maxVictoryValue );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		void fn_0054c0d5();
		tClientHex& operator=( const tClientHex& other );

		int8u	m_0c;
		int8u	m_0d;
		int32	m_10;
		bool	m_14;
		bool	m_15;
		float	m_18;
		float	m_1c;
		float	m_20;
		float	m_24;
		int8u	m_28;
		int8u	m_29;
		int8u	m_2a;
	};

};

// 0x1c from a local in the map initialize procedure.
typedef char nStoredProcedureArguments_tMetaMapDataRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tMetaMapDataRequest ) == 0x1c ? 1 : -1 ];

// MATCH-ONLY: the original keeps one body (0x005bd3db) for this vector's destructor and the chat
// channels', whose elements have the same size and a virtual destructor too; it is claimed under
// the channels' name (unsorted/fn_005BD000.cpp), so the call goes through that name.
// VC6 does not expand a destructor of the response that holds this inline one; the unit of 0x005e08aa,
// where the original expands it, defines MAP_DATA_CHANNEL_VECTOR and holds the channels' vector.
#ifndef MAP_DATA_CHANNEL_VECTOR
typedef std::vector< tChatChannel > fn_005bd3db_vector;
template<> inline std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::~vector()
{
	( (fn_005bd3db_vector*)this )->~fn_005bd3db_vector();
}
#endif

#endif
