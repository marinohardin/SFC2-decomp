// Evidence:  class (RTTI; vftable 0x0079b5a4; original file unknown)

#include "unsorted/tOfficerSystem.h"

class tOfficerGroupSystem : public tIndividualShipSystem
{
public:
    virtual void vfunction40(float param_1);

    // HYPOTHESIS: the seven officer systems of the group; their order and roles are not known.
    tOfficerSystem* field_58;
    tOfficerSystem* field_5c;
    tOfficerSystem* field_60;
    tOfficerSystem* field_64;
    tOfficerSystem* field_68;
    tOfficerSystem* field_6c;
    tOfficerSystem* field_70;
};

// FUNCTION: STARFLEETOP 0x0043aa06
void tOfficerGroupSystem::vfunction40(float param_1)
{
    if (field_58)
    {
        field_58->vfunction40(param_1);
    }
    if (field_60)
    {
        field_60->vfunction40(param_1);
    }
    if (field_64)
    {
        field_64->vfunction40(param_1);
    }
    if (field_68)
    {
        field_68->vfunction40(param_1);
    }
    if (field_6c)
    {
        field_6c->vfunction40(param_1);
    }
    if (field_70)
    {
        field_70->vfunction40(param_1);
    }
    if (field_5c)
    {
        field_5c->vfunction40(param_1);
    }
}
