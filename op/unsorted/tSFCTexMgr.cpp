#include "unsorted/tSFCTexMgr.h"
#include "unsorted/fn_008cc620_object.h"

extern tSFCTexMgrEx g_tSFCTexMgrEx;

// MATCH-ONLY: an inline function, so that VC6 stores the address when the program starts, as the
// original does, and not in the initialized data.
inline fn_008cc620_object_00500000* fn_emit_0040ee68()
{
    return (fn_008cc620_object_00500000*)&g_tSFCTexMgrEx;
}
// MATCH-ONLY: the manifest tool reads a global's definition only without a parameter list.
#define EMIT_0040EE68 fn_emit_0040ee68()

// HYPOTHESIS: the texture manager other units reach through this pointer is g_tSFCTexMgrEx.
// FUNCTION: STARFLEETOP 0x0040ee68
fn_008cc620_object_00500000* g_008cc620 = EMIT_0040EE68;

// FUNCTION: STARFLEETOP 0x0040ee47
// FUNCTION: STARFLEETOP 0x0040ee73
tSFCTexMgrEx::~tSFCTexMgrEx()
{
    tTexMgr* mgr = tTexMgr::fList;
    if (mgr)
    {
        for (int i = 0; i < 0x1000; i++)
        {
            if (m_entries[i].m08)
            {
                mgr->mDeleteTexBmp(i + 1);
                m_entries[i].m08 = 0;
            }
        }
    }
}
