//	nStoredProcedureArguments__tPreparedMissionKey.h
//
//	HYPOTHESIS: no RTTI names this class; the name and namespace are placeholders kept from the
//	units that declared it. tExistPreparedMissionRequest (StreamOut 0x00550923) and
//	tKillPreparedMissionRequest (StreamOut 0x00550e5f) each stream a 0x10-byte key through the
//	tStreamable operator, and both are taken to hold the same class.
//
#if !defined( nStoredProcedureArguments__tPreparedMissionKey_h )
#define nStoredProcedureArguments__tPreparedMissionKey_h

#include "Common/DataStore/Streamable.h"

namespace nStoredProcedureArguments { class tPreparedMissionKey : public nDataStore::tStreamable
{
public:
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	virtual void StreamIn( nDataStore::tInput& input );
	char pad[4];
}; }

typedef char nStoredProcedureArguments_tPreparedMissionKey_size_is_0x10[ sizeof( nStoredProcedureArguments::tPreparedMissionKey ) == 0x10 ? 1 : -1 ];

#endif
