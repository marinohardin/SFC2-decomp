//	nStoredProcedureArguments__tUpdateShipsRequest.h
//
//	Name from the exe's RTTI (tUpdateShipsRequest, derived from nSwitch::tRequestWithResponse).
//
#if !defined( nStoredProcedureArguments__tUpdateShipsRequest_h )
#define nStoredProcedureArguments__tUpdateShipsRequest_h

#include <vector>

#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tShip.h"

// The destructor is specialized in unsorted/fn_0054D244.cpp.
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

namespace nStoredProcedureArguments
{
	class tUpdateShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Name from RTTI; the vftable (0x007b1c6c) and its two stream functions.
		class tUpdateShipsResponse : public nSwitch::tResponse
		{
		public:
			tUpdateShipsResponse( int32 param_1 );
			tUpdateShipsResponse* scalar_deleting_destructor( unsigned char flags );
			// The destructor is the implicit one: 0x0055c6a7 stores no vftable.

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			std::vector<nDatabase::tID> field_10;
			std::vector<tShip> field_20;
		};

		tUpdateShipsRequest();
		tUpdateShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		// HYPOTHESIS: the first argument's type; the constructor only passes it on to 0x0055c896.
		tUpdateShipsRequest( const std::vector<nDatabase::tDatabaseObjectUpdate>& updates, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 );
		void fn_0055c896( const std::vector<nDatabase::tDatabaseObjectUpdate>& updates );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: the type follows the destructor the exe's destructor calls (0x0054d244).
		std::vector<nDatabase::tDatabaseObjectUpdate> m_18;
	};
}

#endif
