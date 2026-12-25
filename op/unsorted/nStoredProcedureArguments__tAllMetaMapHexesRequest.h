//	nStoredProcedureArguments__tAllMetaMapHexesRequest.h
//
//	The request for every hex of the meta map, and its response. Only what the rebuilt functions
//	need is declared yet.
//
#if !defined( nStoredProcedureArguments__tAllMetaMapHexesRequest_h )
#define nStoredProcedureArguments__tAllMetaMapHexesRequest_h

#pragma once

#include <vector>

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMetaMapHex.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI (.?AVtAllMetaMapHexesRequest@nStoredProcedureArguments@@).
	class tAllMetaMapHexesRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Name from the exe's RTTI. The vector holds 0xd0-byte elements (the vector destructor
		// 0x0054b3b5 steps by that size and destroys each through its virtual destructor), which
		// is the size of tMetaMapHex.
		class tResponse : public nDataStore::tStreamable
		{
		public:
			tResponse();
			// The destructor is the compiler's own; the original's deleting destructor is
			// written out (see the unit).
			tResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			std::vector< tMetaMapHex > m_0c;
		};

		tAllMetaMapHexesRequest();	// 0x0054acd8
		// HYPOTHESIS: the reply address and a second argument, as the base takes them.
		tAllMetaMapHexesRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		// Slots 1 and 2 of the vftable (0x0055f8b1, 0x0055f8bd). Other requests' vftables share
		// the two bodies.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: the original has only the one slot-2 override (vfunction3 here, because the
		// base names it so); this declaration keeps the class instantiable until the base declares
		// tStreamable's StreamIn.
		virtual void StreamIn( nDataStore::tInput& input );
	};

};

#endif
