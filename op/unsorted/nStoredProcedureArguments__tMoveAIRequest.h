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
#include "unsorted/nSwitch__tResponse.h"

// Name from the exe's RTTI; 0x18 bytes in 0x005b493a's frame: no member of its own.
// One line, so tools/manifest.py qualifies the class with its namespace.
namespace nStoredProcedureArguments { class tMoveAIRequest : public nSwitch::tRequestWithResponse
    {
    public:
        tMoveAIRequest();
        tMoveAIRequest(tSmartPtr<tObject_005d3679> replyAddress, int32 param_2);
        virtual ~tMoveAIRequest();

        virtual void StreamOut(nDataStore::tOutput& output) const;
        virtual void StreamIn(nDataStore::tInput& input);

        // Name from the exe's RTTI; vftable 0x007b3f78, no member of its own.
        class tMoveAIRequestResponse : public nSwitch::tResponse
        {
        public:
            tMoveAIRequestResponse() : nSwitch::tResponse(0) {}
        };
    };
};

typedef char nStoredProcedureArguments_tMoveAIRequest_size_is_0x18[ sizeof( nStoredProcedureArguments::tMoveAIRequest ) == 0x18 ? 1 : -1 ];

#endif
