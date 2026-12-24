//	nStoredProcedureArguments__tUpdateCharactersRequest.h
//
//	The request that writes characters back. Only what the rebuilt functions need is declared
//	yet.
//
#if !defined( nStoredProcedureArguments__tUpdateCharactersRequest_h )
#define nStoredProcedureArguments__tUpdateCharactersRequest_h

#pragma once

#include <vector>

#include "Common/SmartPtr.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tServCharacter.h"

// The destructor is specialized in unsorted/fn_0054D244.cpp.
template<> std::vector<nDatabase::tDatabaseObjectUpdate>::~vector();

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names the class; 0x005682b2 holds it in 0x28 bytes with 0x38-byte
	// records (destroyed by 0x0054d244) at +0x18, taken to be updates.
	class tUpdateCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tUpdateCharactersResponse;

		tUpdateCharactersRequest();

		// HYPOTHESIS: the constructor (0x00553aa5) takes the address the response goes to.
		tUpdateCharactersRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2 );
		// HYPOTHESIS: 0x00553b0b also stores an update made from the object passed, as
		// tMetaMapHexUpdateRequest's constructor at 0x0054d16c does.
		tUpdateCharactersRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, const nDatabase::tDatabaseObject& object );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: records the characters to write back.
		void fn_00553ba5( const std::vector<tServCharacter>& characters );

		std::vector<nDatabase::tDatabaseObjectUpdate> m_18;
	};

};

#endif
