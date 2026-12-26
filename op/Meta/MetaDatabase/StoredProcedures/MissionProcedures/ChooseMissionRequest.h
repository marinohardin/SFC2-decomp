//	ChooseMissionRequest.h
//
//	The request that chooses a mission, its mission selections and its response (RTTI names all
//	three in nStoredProcedureArguments; vftables 0x007b1354, 0x007b1334 and 0x007b1344).
//
#if !defined( ChooseMissionRequest_h )
#define ChooseMissionRequest_h

#pragma once

#include <string>
#include <vector>

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tPoliticalTensionMatrix.h"

namespace nStoredProcedureArguments
{

	// Layout from the constructors 0x0054fea7 (default: the vector empty, +0x28 = 45000,
	// object version 2) and 0x0054ff2c, the destructor 0x0054fef7 (the vector's destructor
	// 0x0045275f at +0x18) and the stream functions 0x0054ffa3 / 0x0054ffe5.
	class tChooseMissionRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// 0x20 bytes: a name and a flag (constructors 0x0054fbd9 and 0x0054fc8b, destructor
		// 0x0054fc54, stream functions 0x0054fceb / 0x0054fd15).
		class tMissionSelection : public nDataStore::tStreamable
		{
		public:
			tMissionSelection();
			// 0x0054fc8b (ret 8): the string copied into +0xc, the flag into +0x1c.
			tMissionSelection( const std::string& name, bool flag );
			// No destructor is declared: 0x00550150 destroys one without storing its vtable.
			// MATCH-ONLY: the compiler's implicit copy constructor (0x0055021b, used by the
			// selections vector), written out so that it can carry its address.
			tMissionSelection( const tMissionSelection& other );

			virtual void StreamOut( nDataStore::tOutput& output ) const;
			virtual void StreamIn( nDataStore::tInput& input );

			std::string field_0c;
			bool field_1c;
		};

		// 0x28 bytes (constructors 0x0054fd38 and 0x0054fdcd, destructor 0x0054fd98, stream
		// functions 0x0054fe2e / 0x0054fe6f: +0x10 through tOutput's unsigned long operator,
		// then the ID, then the flag).
		class tChooseMissionResponse : public nSwitch::tResponse
		{
		public:
			// 0x0054fd38 (ret 4): the argument goes to tResponse's constructor; +0x10 = -1,
			// +0x24 = true. HYPOTHESIS: the argument is the request answered, as for the other
			// responses.
			tChooseMissionResponse( const tChooseMissionRequest* pRequest );
			// 0x0054fdcd (ret 0x1c).
			tChooseMissionResponse( int32u param_1, nDatabase::tID id, bool flag, const tChooseMissionRequest* pRequest );
			// No destructor is declared: 0x0054fd98 stores no vtable, as VC6's implicit one.

			virtual void StreamOut( nDataStore::tOutput& output ) const;
			virtual void StreamIn( nDataStore::tInput& input );

			int32u field_10;
			nDatabase::tID field_14;
			bool field_24;
		};

		tChooseMissionRequest();
		// 0x0054ff2c (ret 0x14): the reply address and one dword go to tRequestWithResponse's
		// constructor (0x00716370); the selections are copied (0x00550092), then +0x28, +0x2c.
		tChooseMissionRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, const std::vector<tMissionSelection>& selections, int32u value, bool flag );
		// No destructor is declared: 0x0054fef7 stores no vtable, as VC6's implicit one.

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );
		// Declared so that the class is not abstract; its body still has the name vfunction3.
		virtual void StreamIn( nDataStore::tInput& input );

		std::vector< tMissionSelection > fSelections;
		int32u fValue;
		bool fFlag;
	};

};

// Defined in unsorted/fn_0045275F.cpp (0x0045275f).
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// MATCH-ONLY: the original's is the library's own destructor. Its body is the one at 0x0045275f,
// shared as in unsorted/tStoresState__tFighterInfo.h; the cast calls it by its claimed name.
typedef std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector > fn_0045275f_vector;
template<> inline std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >::~vector()
{
	( (fn_0045275f_vector*)this )->fn_0045275f_vector::~fn_0045275f_vector();
}

typedef char nStoredProcedureArguments_tChooseMissionRequest_size_is_0x30[ sizeof( nStoredProcedureArguments::tChooseMissionRequest ) == 0x30 ? 1 : -1 ];
typedef char nStoredProcedureArguments_tMissionSelection_size_is_0x20[ sizeof( nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection ) == 0x20 ? 1 : -1 ];
typedef char nStoredProcedureArguments_tChooseMissionResponse_size_is_0x28[ sizeof( nStoredProcedureArguments::tChooseMissionRequest::tChooseMissionResponse ) == 0x28 ? 1 : -1 ];

#endif
