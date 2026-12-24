//	nStoredProcedureArguments__tGetCharactersRequest.h
//
//	The request that reads characters, and its response. Only what the rebuilt functions need
//	is declared yet.
//
#if !defined( nStoredProcedureArguments__tGetCharactersRequest_h )
#define nStoredProcedureArguments__tGetCharactersRequest_h

#pragma once

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tServCharacter.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names the response; 0x005682b2 holds it in 0x20 bytes with the
	// characters at +0x10 (named by that function's assertion text).
	class tGetCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tGetCharactersRequest();
		// HYPOTHESIS: the parameter names; a request with no identifiers.
		tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, bool param_3 );
		// 0x0055383d: a request for one character.
		tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& characterID, bool param_4 );
		// 0x005538bb; 0x005953d9 gives it the reply address, the value from 0x00719580, and the
		// identifiers and the flag of the request it answers.
		tGetCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const std::vector<nDatabase::tID>& characterIDs, bool param_4 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// The getters of the two members below; the exe shares the first with other classes.
		const std::vector<nDatabase::tID>& fn_0055e877() const;
		bool fn_0055e896() const;

		class tGetCharactersResponse : public nSwitch::tResponse
		{
		public:
			// HYPOTHESIS: the constructor (0x005536da) takes one argument; its type is unknown.
			tGetCharactersResponse( int32 param_1 );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			// HYPOTHESIS: returns the characters; the exe shares the code with other getters.
			std::vector<tServCharacter>& fn_0058c2e1();

			std::vector<tServCharacter> m_10;
		};

		// HYPOTHESIS: the type follows the destructor the implicit destructor calls (0x0053d691).
		std::vector<nDatabase::tID> field_18;
		bool field_28;	// HYPOTHESIS: a byte the default constructor (0x00553757) clears.
	};

};

#endif
