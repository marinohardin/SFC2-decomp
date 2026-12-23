// Evidence:  class (RTTI; vftable 0x0079b8b0; original file unknown)

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tDamageControlGroupSystem.h"
#include "unsorted/tValueBase.h"

class tEngineeringOfficerSystem : public tOfficerSystem
{
public:
    virtual void vfunction39(float param_1);

    // HYPOTHESIS: the number of repairs left; negative until slot 38 first sets it from the
    // damage control rating. field_b4 shows it.
    int field_b0;
    tMinMaxFloat field_b4;
    // HYPOTHESIS: the level of the system under repair, with its limits.
    tMinMaxFloat field_d8;
    // HYPOTHESIS: the repair rate; 0 while no repair is running.
    float field_fc;
    // HYPOTHESIS: the repair queue, the system under repair first, and its length.
    tRepairableShipSystem* field_100[6];
    int field_118;
};

// FUNCTION: STARFLEETOP 0x0043b534
// HYPOTHESIS: per-frame update; repairs the first system of the queue and starts the next one.
void tEngineeringOfficerSystem::vfunction39(float param_1)
{
    vfunction33_result* owner = vfunction33();
    tRepairableShipSystem::vfunction39(param_1);

    if (field_b0 < 0)
    {
        tDamageControlGroupSystem* group = field_2c->vfunction71();
        int rating = 0;
        if (group != 0)
        {
            rating = group->fn_00438c64();
        }
        int count = rating;
        if (rating > 8.0f)
        {
            count = 8;
        }
        if (owner->field_874 == 1)
        {
            count = 0;
        }
        field_b0 = count;
        field_b4.vfunction3(count);
    }

    if (field_b0 <= 0)
    {
        for (int i = 1; i < 5; i++)
        {
            field_100[i] = 0;
        }
    }

    if (field_100[0] != 0)
    {
        field_100[0]->vfunction90(param_1 * field_fc, 1);
        tMinMaxFloat* level = &field_d8;
        level->vfunction4(field_100[0]->vfunction58());
        level->vfunction3(field_100[0]->vfunction56());
        if (field_d8 >= field_d8.get_m1c())
        {
            level->vfunction5(0.0f);
            level->vfunction4(1.0f);
            level->vfunction3(0.0f);
            field_fc = 0.0f;
            for (int i = 0; i < 5; i++)
            {
                field_100[i] = field_100[i + 1];
            }
            field_100[5] = 0;
            field_118--;
        }
    }

    if (field_100[0] != 0 && field_b0 != 0 && field_fc == 0.0f)
    {
        field_100[0]->vfunction91(4, 0);
        tMinMaxFloat* level = &field_d8;
        level->vfunction5(field_100[0]->vfunction56());
        level->vfunction4(field_100[0]->vfunction58());

        tDamageControlGroupSystem* group = field_2c->vfunction71();
        float rate = 0.0f;
        if (group != 0)
        {
            rate = group->fn_00438c64();
        }
        switch (field_80)
        {
        case 1:
            rate *= 0.5;
            break;
        case 4:
            rate *= 1.25;
        case 5:
            rate *= 1.5;
            break;
        }
        field_fc = rate;
        if (rate > 0.0)
        {
            field_b0--;
            field_b4.vfunction3(field_b0);
        }
    }
}
