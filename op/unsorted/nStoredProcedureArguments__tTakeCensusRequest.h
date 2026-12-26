//	nStoredProcedureArguments__tTakeCensusRequest.h
//
//	Name from the exe's RTTI (.?AVtTakeCensusRequest@nStoredProcedureArguments@@), whose base
//	is nSwitch::tRequestWithResponse. Vftable 0x007b121c: the scalar deleting destructor
//	0x0054eec4, StreamOut 0x0054ef4f, StreamIn 0x0054ef9a, then the base's slots.
//	Constructors 0x0054eeb2 and 0x0054eee0, destructor 0x0054ef44.
//
#if !defined( nStoredProcedureArguments__tTakeCensusRequest_h )
#define nStoredProcedureArguments__tTakeCensusRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nSwitch__tResponse.h"

// Name from the exe's RTTI; 0x1c bytes in 0x005b48c5's frame.
namespace nStoredProcedureArguments { class tTakeCensusRequest : public nSwitch::tRequestWithResponse
    {
    public:
        tTakeCensusRequest();
        // HYPOTHESIS: the parameters' meanings are not recovered.
        tTakeCensusRequest(tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, int32 param_3, int32 param_4);
        virtual ~tTakeCensusRequest();

        // 0x0054ef4f: the base's StreamOut, then the 16-bit values at +0x18 and +0x1a, each
        // through 0x0054ef79; 0x0054ef9a reads them back with 0x0054efc2 after the base's
        // slot 2.
        virtual void StreamOut(nDataStore::tOutput& output) const;
        virtual void StreamIn(nDataStore::tInput& input);

        // Name from the exe's RTTI. HYPOTHESIS: no member of its own, as 0x005b40e8 builds it.
        class tTakeCensusRequestResponse;

    private:
        // HYPOTHESIS: signedness; probably the constructor's third and fourth arguments.
        int16 field_18;
        int16 field_1a;
    };
}

namespace nStoredProcedureArguments { class tTakeCensusRequest::tTakeCensusRequestResponse : public nSwitch::tResponse
    {
    public:
        tTakeCensusRequestResponse() : nSwitch::tResponse(0) {}
        // MATCH-ONLY: the scalar deleting destructor, written out as a member.
        tTakeCensusRequestResponse* scalar_deleting_destructor( unsigned char flags );
    };
}

typedef char nStoredProcedureArguments_tTakeCensusRequest_size_is_0x1c[ sizeof( nStoredProcedureArguments::tTakeCensusRequest ) == 0x1c ? 1 : -1 ];

#endif
