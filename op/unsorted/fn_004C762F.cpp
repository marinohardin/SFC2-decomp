// Unit:      unsorted/fn_004C762F.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

// HYPOTHESIS: only the members the global's generated functions need; the full
// declaration belongs with the class's own functions.
class tQuickTipMgr_Base
{
public:
    virtual ~tQuickTipMgr_Base();
};

class tQuickTipMgr_SFC : public tQuickTipMgr_Base
{
public:
    tQuickTipMgr_SFC();
    virtual ~tQuickTipMgr_SFC();
};
// FUNCTION: STARFLEETOP 0x004c7639
// FUNCTION: STARFLEETOP 0x004c762f
tQuickTipMgr_SFC g_009254a0;
