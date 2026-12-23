//	tIndividualShipSystemList.cpp: tIndividualShipSystemList members.
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tSensorGroupSystem.h"

// FUNCTION: STARFLEETOP 0x00453c0a
void tIndividualShipSystemList::vfunction34()
{
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem))
        pSystem->vfunction78();
}

// FUNCTION: STARFLEETOP 0x00453c30
void tIndividualShipSystemList::vfunction35(float param_1)
{
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem))
        pSystem->vfunction77(param_1);
}

// MATCH-ONLY: the adding step as one inline; the original has no body of its own for it.
static inline void fn_00453dc4_add(tMinMaxFloat& value, float amount)
{
    value.vfunction3(amount + value.m18);
}

// FUNCTION: STARFLEETOP 0x00453dc4
void tIndividualShipSystemList::fn_00453dc4(tIndividualShipSystem* pSystem, float param_2)
{
    if (param_2 > 0.0f) {
        fn_00453dc4_add(m434, param_2);
        if (pSystem->vfunction26() || pSystem->vfunction27() || pSystem->vfunction29())
            fn_00453dc4_add(m510, param_2);
        else if (dynamic_cast<tSensorGroupSystem*>(pSystem))
            fn_00453dc4_add(m480, param_2);
        else if (dynamic_cast<tTractorSystem*>(pSystem))
            fn_00453dc4_add(m4c8, param_2);
        else
            fn_00453dc4_add(m55c, param_2);
    }
}

// FUNCTION: STARFLEETOP 0x00453e85
void tIndividualShipSystemList::fn_00453e85(tIndividualShipSystem* pSystem, float param_2, bool param_3)
{
    if (param_2 > 0.0f) {
        fn_00453dc4_add(m410, param_2);
        if (param_3)
            field_458 += param_2;
        if (!pSystem->vfunction26() && !pSystem->vfunction27() && !pSystem->vfunction29()) {
            if (dynamic_cast<tSensorGroupSystem*>(pSystem))
                fn_00453dc4_add(m45c, param_2);
            else if (dynamic_cast<tTractorSystem*>(pSystem))
                fn_00453dc4_add(m4a4, param_2);
            else
                fn_00453dc4_add(m538, param_2);
        }
        else {
            fn_00453dc4_add(m4ec, param_2);
            if (param_3)
                field_534 += param_2;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00454291
float tIndividualShipSystemList::vfunction32(int param_1)
{
    if (param_1 == 0)
        return m510.m18;
    else if (param_1 == 2)
        return m480.m18;
    else if (param_1 == 3)
        return m4c8.m18;
    return 0.0f;
}
