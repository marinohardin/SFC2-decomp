//	nStoredProcedureArguments__tKillShipsRequest.h
//
//	The request that kills ships, and its response. Only what the rebuilt functions need is
//	declared yet.
//
#if !defined( nStoredProcedureArguments__tKillShipsRequest_h )
#define nStoredProcedureArguments__tKillShipsRequest_h

#pragma once

#include <vector>

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_00568538_object.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments
{

	// RTTI names both classes. 0x005682b2 holds the response in 0x20 bytes with ship IDs at
	// +0x10; the request sits in nAsyncDatabaseProcedure::tKillShips at +0x48.
	class tKillShipsRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tKillShipsResponse : public nSwitch::tResponse
		{
		public:
			// HYPOTHESIS: the constructor (0x0055919d) is given the request it answers.
			tKillShipsResponse( const tKillShipsRequest* pRequest );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			// HYPOTHESIS: returns the IDs of the ships killed; the exe shares the code with other
			// getters.
			std::vector<nDatabase::tID>& fn_0058c2e1();
			// HYPOTHESIS: the response's copy assignment; the cast names 0x00568538 as
			// unsorted/fn_00568538.cpp claims it, on a placeholder class.
			void fn_00568538( const tKillShipsResponse& response ) { *(fn_00568538_object*)this = (const fn_00568538_object&)response; }

			std::vector<nDatabase::tID> m_10;
		};

		tKillShipsRequest();
		// HYPOTHESIS: the second argument's meaning is not recovered.
		tKillShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, const std::vector<nDatabase::tID>& param_4 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tKillShipsRequest* scalar_deleting_destructor( unsigned char flags );

		// The destructor is implicit: 0x005592be stores no vtable pointer before it destroys
		// +0x28 and +0x18 and calls the base's. The unit claims it by its decorated symbol.

		// HYPOTHESIS: returns the IDs of the ships to kill.
		const std::vector<nDatabase::tID>& fn_005596e9() const;

		// The constructor (0x00559258) builds a tID at +0x18 and a vector at +0x28.
		nDatabase::tID m_18;
		std::vector<nDatabase::tID> m_28;
	};

};

#endif
