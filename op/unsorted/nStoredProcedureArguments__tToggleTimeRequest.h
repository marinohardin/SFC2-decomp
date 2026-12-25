//	nStoredProcedureArguments__tToggleTimeRequest.h
//
//	The functions of this class are in unsorted/nStoredProcedureArguments__tToggleTimeRequest.cpp.
//
#if !defined( nStoredProcedureArguments__tToggleTimeRequest_h )
#define nStoredProcedureArguments__tToggleTimeRequest_h

#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: one flag at +0x0c; its name is not recovered.
namespace nStoredProcedureArguments { class tToggleTimeRequest : public nDataStore::tStreamable
    {
    public:
        tToggleTimeRequest( bool param_1 );
        virtual ~tToggleTimeRequest();
        virtual void StreamOut( nDataStore::tOutput& output ) const;
        virtual void StreamIn( nDataStore::tInput& input );
        tToggleTimeRequest* scalar_deleting_destructor( unsigned char flags );
        bool field_0c;
    };
}

#endif
