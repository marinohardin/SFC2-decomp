//	unsorted/nStoredProcedureArguments__tToggleTimeRequest.h
//
//	Name from the exe's RTTI (.?AVtToggleTimeRequest@nStoredProcedureArguments@@). Its functions
//	are in unsorted/nStoredProcedureArguments__tToggleTimeRequest.cpp.

#if !defined( nStoredProcedureArguments__tToggleTimeRequest_h )
#define nStoredProcedureArguments__tToggleTimeRequest_h

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: one flag at +0x0c; its name is not recovered.
namespace nStoredProcedureArguments { class tToggleTimeRequest : public nDataStore::tStreamable
    {
    public:
        tToggleTimeRequest();	// 0x0054f305
        tToggleTimeRequest( bool param_1 );
        virtual ~tToggleTimeRequest();
        virtual void StreamOut( nDataStore::tOutput& output ) const;
        virtual void StreamIn( nDataStore::tInput& input );
        tToggleTimeRequest* scalar_deleting_destructor( unsigned char flags );
        // HYPOTHESIS: the getter of the flag; 0x005c5f1e hands its result to the clock relay.
        bool fn_0054f395() const;
        bool field_0c;
    };
}

#endif
