//	nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest.h
//
//	The request for the political tension matrix and its response. Only what the rebuilt
//	functions need is declared yet.
//
#if !defined( nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest_h )
#define nStoredProcedureArguments__tGetPoliticalTensionMatrixRequest_h

#pragma once

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tPoliticalTensionMatrix.h"

namespace nStoredProcedureArguments
{

	// HYPOTHESIS: RTTI names both classes. 0x0056571c holds the request in 0x18 bytes and
	// destroys it as a tRequestWithResponse, and the response in 0x70 bytes with a
	// tPoliticalTensionMatrix at +0x10.
	class tGetPoliticalTensionMatrixRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetPoliticalTensionMatrixResponse : public nSwitch::tResponse
		{
		public:
			tGetPoliticalTensionMatrixResponse();
// MATCH-ONLY: the response's unit takes the implicit destructor, which stores no vftable as 0x0054e252 does.
#ifndef tGetPoliticalTensionMatrixResponse_IMPLICIT_DESTRUCTOR
			virtual ~tGetPoliticalTensionMatrixResponse();
#endif
			// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
			tGetPoliticalTensionMatrixResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			tPoliticalTensionMatrix m_10;
		};

		tGetPoliticalTensionMatrixRequest();
		// HYPOTHESIS: the reply address and a second argument, as the base takes them.
		tGetPoliticalTensionMatrixRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
	};

};

#endif
