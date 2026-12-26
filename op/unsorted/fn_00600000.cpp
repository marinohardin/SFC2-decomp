#include "Common/Thread/Optex.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterMedalsChanged.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_0042A000.cpp.
inline tOptex::tGuard::~tGuard()
{
    if (fNeedToLeave) {
        fOptex->Leave();
    }
}

#include "unsorted/fn_00600035_owner.h"








// HYPOTHESIS: the rebuild resets the unwind state before the Leave call; the original does not.
// FUNCTION: STARFLEETOP 0x00600035
void fn_00600035_owner::fn_00600035(tMetaClientCreator **out)
{
    tOptex::tGuard guard(&m_b8);
    *out = reinterpret_cast<tMetaClientCreator *>(new nAsyncClientPlayerProcedures::tCharacterRankChanged);
}

// HYPOTHESIS: the rebuild resets the unwind state before the Leave call; the original does not.
// FUNCTION: STARFLEETOP 0x00600094
void fn_00600035_owner::fn_00600094(tMetaClientCreator **out)
{
    tOptex::tGuard guard(&m_b8);
    *out = reinterpret_cast<tMetaClientCreator *>(new nAsyncClientPlayerProcedures::tCharacterMedalsChanged);
}
