//	nStoredProcedureArguments__tMetaMapHexUpdateRequest.h
//
//	The request that stores an update of a meta map hex, and its response. Only what the
//	rebuilt functions need is declared yet.
//
#if !defined( nStoredProcedureArguments__tMetaMapHexUpdateRequest_h )
#define nStoredProcedureArguments__tMetaMapHexUpdateRequest_h

#pragma once

#include <vector>

#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaMapHex.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"

// The destructor is specialized in unsorted/fn_0054D244.cpp.
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names both classes. 0x00566d8a holds the request in 0x28 bytes with a
	// vector of 0x38-byte updates at +0x18 (destroyed by 0x0054d244, read through GetHexUpdateVector),
	// and the response in 0xe0 bytes with a tMetaMapHex at +0x10.
	class tMetaMapHexUpdateRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tMetaMapHexUpdateResponse : public nSwitch::tResponse
		{
		public:
			tMetaMapHexUpdateResponse();

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			tMetaMapHex m_10;
		};

		tMetaMapHexUpdateRequest();
		// HYPOTHESIS: the constructor (0x0054d106) takes the address the response goes to.
		tMetaMapHexUpdateRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		// HYPOTHESIS: 0x0054d16c also stores an update made from the object passed. The bytes show
		// only that it converts to a tDatabaseObject at offset 0; it may be declared as a tMetaMapHex.
		tMetaMapHexUpdateRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tDatabaseObject& object );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// The name is the one 0x00566d8a's assertion text gives (0x0055e877).
		const std::vector<nDatabase::tDatabaseObjectUpdate>& GetHexUpdateVector() const;

		std::vector<nDatabase::tDatabaseObjectUpdate> m_18;
	};

	// MATCH-ONLY: the exe shares the getter's code (0x0055e877) with other requests; it is called by
	// the name the symbol table has.
	inline const std::vector<nDatabase::tDatabaseObjectUpdate>& tMetaMapHexUpdateRequest::GetHexUpdateVector() const
	{
		return (const std::vector<nDatabase::tDatabaseObjectUpdate>&)( (const tGetCharactersRequest*)this )->fn_0055e877();
	}

};

#endif
