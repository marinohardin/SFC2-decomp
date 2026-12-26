//	nStoredProcedureArguments__tUpdatePreparedMissionRequest.h
//
//	Name and namespace from the exe's RTTI
//	(.?AVtUpdatePreparedMissionRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b14e4: the scalar deleting destructor
//	0x005519c8, StreamOut 0x0054f76c (shared with tMetaMapDescStore), StreamIn 0x00551a84,
//	then the base's slots. Constructors 0x0055198d and 0x00551a19, destructor 0x005519e4.
//
#if !defined( nStoredProcedureArguments__tUpdatePreparedMissionRequest_h )
#define nStoredProcedureArguments__tUpdatePreparedMissionRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tPreparedMissions.h"

namespace nStoredProcedureArguments { class tUpdatePreparedMissionRequest : public nSwitch::tRequestWithResponse
{
public:
	// HYPOTHESIS: 0x0055198d takes no argument; 0x00551a19 takes the three 0x0057d24a hands it.
	// Parameter names are not recovered.
	tUpdatePreparedMissionRequest();
	// 0x00551a19. HYPOTHESIS: the parameter names.
	tUpdatePreparedMissionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tPreparedMissions& param_3 );
	// The destructor is the implicit one. 0x005519e4 destroys fData and the base without
	// storing the vftable, which a written empty destructor does here.
	virtual void StreamOut( nDataStore::tOutput& output ) const;
	// Declared so that the class is not abstract; its body still has the name vfunction3.
	virtual void StreamIn( nDataStore::tInput& input );
	virtual void vfunction3( nDataStore::tInput& input );
	// The constructor 0x0055198d and the destructor 0x005519e4 call tPreparedMissions' own on it.
	tPreparedMissions fData;
	// Defined in its own unit (constructor 0x00551959).
	class tUpdatePreparedMissionResponse;
}; }

// 0x18 for the base and 0x98 for the member.
typedef char nStoredProcedureArguments_tUpdatePreparedMissionRequest_size_is_0xb0[ sizeof( nStoredProcedureArguments::tUpdatePreparedMissionRequest ) == 0xb0 ? 1 : -1 ];

#endif
