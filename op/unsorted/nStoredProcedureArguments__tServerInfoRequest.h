//	nStoredProcedureArguments__tServerInfoRequest.h
//
//	Name from the exe's RTTI (.?AVtServerInfoRequest@nStoredProcedureArguments@@);
//	vftable 0x007b1edc, constructor 0x0055fe63, destructor 0x0055fe93.
//
#if !defined( nStoredProcedureArguments__tServerInfoRequest_h )
#define nStoredProcedureArguments__tServerInfoRequest_h

#pragma once

#include "Common/DataStore/Streamable.h"

namespace nStoredProcedureArguments
{

// HYPOTHESIS: the base is tStreamable itself. The local request in 0x005d1bbe takes 0xc bytes,
// the size of tStreamable, where nSwitch::tRequestWithResponse has 0x18.
class tServerInfoRequest : public nDataStore::tStreamable
{
public:
	tServerInfoRequest();
	virtual ~tServerInfoRequest();
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	tServerInfoRequest* scalar_deleting_destructor( unsigned char flags );
};

}

#endif
