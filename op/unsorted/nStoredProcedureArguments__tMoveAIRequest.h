//	nStoredProcedureArguments__tMoveAIRequest.h
//
//	Name from the exe's RTTI (.?AVtMoveAIRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b10e4: the scalar deleting destructor
//	0x0054e161, StreamOut 0x0055f8b1 and StreamIn 0x0055f8bd (bodies the exe shares with
//	tCauseTurnBreak's), then the base's slots. Constructors 0x0054e14f and 0x0054e17d,
//	destructor 0x0054e1d1.
//
#if !defined( nStoredProcedureArguments__tMoveAIRequest_h )
#define nStoredProcedureArguments__tMoveAIRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tAddressMgr.h"

namespace nStoredProcedureArguments
{
    // Name from the exe's RTTI; 0x18 bytes in 0x005b493a's frame: no member of its own.
    class tMoveAIRequest : public nSwitch::tRequestWithResponse
    {
    public:
        tMoveAIRequest(tSmartPtr<tObject_005d3679> replyAddress);
        virtual ~tMoveAIRequest();

        virtual void StreamOut(nDataStore::tOutput& output) const;
        virtual void StreamIn(nDataStore::tInput& input);
    };
}

typedef char nStoredProcedureArguments_tMoveAIRequest_size_is_0x18[ sizeof( nStoredProcedureArguments::tMoveAIRequest ) == 0x18 ? 1 : -1 ];

#endif
