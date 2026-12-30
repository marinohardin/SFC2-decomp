#ifndef tMetaClientMissionPanelCreator_h
#define tMetaClientMissionPanelCreator_h

#include <string>

#include "Common/Database/DatabaseID.h"
#include "Common/SmartPtr.h"
#include "Meta/MetaDatabase/StoredProcedures/MissionProcedures/ChooseMissionRequest.h"
#include "unsorted/fn_005ef938_object.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tMetaClientPanel.h"

// Name from the exe's RTTI; 0x1ac bytes (passed to operator new at 0x005ed86e). Only the members
// the destructor destroys are placed. The constructor is 0x005ecf43.
class tMetaClientMissionPanel : public tMetaClientPanel
{
public:
    tMetaClientMissionPanel();
    virtual ~tMetaClientMissionPanel();

    virtual void fn_slot14( long id, long, long, long, long, long, long, long );
    // HYPOTHESIS: 0x005ed188 overrides tMetaClientPanel's slot 15 (vtable order).
    virtual void fn_slot15( void );
    virtual void fn_slot18( void );
    void fn_005ed1b7();
    virtual void fn_slot19( void );
    // HYPOTHESIS: 0x0047a961 calls it on the panel tPanelMgr::dc_GetMissionPanel finds, with the character's
    // database identifier by value.
    void fn_005ed715( nDatabase::tID id );
    // HYPOTHESIS: takes the missions offered and the request's flag from the receive mission lists
    // procedure (0x005ec703).
    void fn_005ed3af( const std::vector< nStoredProcedureArguments::tChooseMissionRequest::tMissionSelection >& selections, bool flag );
    // HYPOTHESIS: stores an address and the word after it.
    void fn_005ed469( nSwitch::tAddress address, int32u param_2 );
    // HYPOTHESIS: clears the names at +0xd8 and both flags; fn_005ed6d1 does it under the lock.
    void fn_005ed4d9();
    void fn_005ed6d1();

protected:
    // MATCH-ONLY: 0x005ed50e is this class's, but its caller names it on tPanelMgr's stand-in.
    friend class fn_005ed4ad_object;
    // The object 0x005ed21c calls 0x005ef938 and 0x005ef958 on; its strings are at +0xdc.
    fn_005ef938_object field_d8;
    bool field_154;
    nSwitch::tAddress field_158;
    int32u field_1a0;    // HYPOTHESIS: set by 0x005ed469 with the address.
    bool field_1a4;
    // HYPOTHESIS: the pointee; only its tRefCount at +0xc is seen.
    tSmartPtr<nSwitch::tAddress> field_1a8;
};

typedef char tMetaClientMissionPanel_size_is_0x1ac[sizeof(tMetaClientMissionPanel) == 0x1ac ? 1 : -1];

class tMetaClientMissionPanelCreator : public tMetaClientCreator {
public:
    tMetaClientMissionPanelCreator();
    virtual ~tMetaClientMissionPanelCreator();
    virtual void vfunction3();
};

#endif
