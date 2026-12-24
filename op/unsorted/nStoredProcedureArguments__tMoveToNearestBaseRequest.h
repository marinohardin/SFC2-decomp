//	nStoredProcedureArguments__tMoveToNearestBaseRequest.h
//
//	Name from the exe's RTTI (.?AVtMoveToNearestBaseRequest@nStoredProcedureArguments@@);
//	vftable 0x007b18f4, constructors 0x005555cd and 0x00555657, destructor 0x00555622.
//
#if !defined( nStoredProcedureArguments__tMoveToNearestBaseRequest_h )
#define nStoredProcedureArguments__tMoveToNearestBaseRequest_h

#pragma once

#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/Streamable.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: the procedure's member at +0x44 is this request; its implicit destructor
	// (a tID at +0xc over tStreamable) is what the procedure's destructor inlines. StreamOut
	// (slot 1, 0x005555bb, shared with tRequestAssignCombatDamagePrestige) writes the tID at
	// +0xc.
	class tMoveToNearestBaseRequest : public nDataStore::tStreamable
	{
	public:
		tMoveToNearestBaseRequest();
		// 0x00555657; 0x005a10fb passes the identifier by value.
		tMoveToNearestBaseRequest( nDatabase::tID param_1 );

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		nDatabase::tID m_0c;
	};

}

// 0x1c: the tID (0x10) after tStreamable (0xc); tMoveToNearestBase's next member is at
// 0x44 + 0x1c.
typedef char nStoredProcedureArguments_tMoveToNearestBaseRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tMoveToNearestBaseRequest ) == 0x1c ? 1 : -1 ];

#endif
