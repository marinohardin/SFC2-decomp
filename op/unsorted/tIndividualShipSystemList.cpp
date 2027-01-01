//	tIndividualShipSystemList.cpp: tIndividualShipSystemList members.
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystemList.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/fn_00452f29_owner.h"

long __stdcall fn_00452ebd(const char* sectionName, const char* key, long def);

// MATCH-ONLY: slot 59 of a system, whose signed result orders the list's members;
// tIndividualShipSystem declares it void, which 0x004dae0e needs to match. Only the slot's place
// is used.
class fn_00453b6f_system
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58();
    virtual int v59();
};

// FUNCTION: STARFLEETOP 0x00453b6f
bool tIndividualShipSystemList::vfunction22(tIndividualShipSystem* pSystem)
{
    if (!pSystem)
        return false;
    int rank = ((fn_00453b6f_system*)pSystem)->v59();
    tIndividualShipSystem* pOther;
    for (pOther = (tIndividualShipSystem*)vfunction3(); pOther; pOther = (tIndividualShipSystem*)mGetNextListMember(pOther)) {
        if (((fn_00453b6f_system*)pOther)->v59() < rank) {
            if (!mInsertBeforeListMember(pSystem, pOther))
                return false;
            break;
        }
    }
    if (!pOther && !mAddToBackOfList(pSystem))
        return false;
    return true;
}

// MATCH-ONLY: slot 44 of a system, seen as returning slot 43's result, which tIndividualShipSystem's
// body (0x004366c3, declared void) forwards. Only the slot's place is used.
class fn_00453bd8_system
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual tIndividualShipSystem* v44(int param_1);
};

// FUNCTION: STARFLEETOP 0x00453bd8
tIndividualShipSystem* tIndividualShipSystemList::vfunction33(int param_1)
{
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem)) {
        tIndividualShipSystem* pFound = ((fn_00453bd8_system*)pSystem)->v44(param_1);
        if (pFound)
            return pFound;
    }
    return 0;
}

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

// MATCH-ONLY: the original calls 0x00452ebd with the global object in ecx, as a member call, but
// the function is claimed as a free __stdcall one; the union makes that call under its name.
// FUNCTION: STARFLEETOP 0x00453c60
int fn_00453c60(const char* name, int a2, int a3)
{
    union
    {
        long (__stdcall* free)(const char*, const char*, long);
        long (fn_00452f29_owner::*member)(const char*, const char*, long);
    } call;
    call.free = fn_00452ebd;
    return (g_0090b510.*call.member)((const char*)a3, name, a2);
}

// FUNCTION: STARFLEETOP 0x00453c77
int tIndividualShipSystem::vfunction17()
{
    int total = 0;
    if (field_24)
    {
        for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)field_24->vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)field_24->mGetNextListMember(pSystem))
            total += pSystem->vfunction17();
    }
    else
    {
        total = vfunction10() * field_18;
    }
    return total;
}

// HYPOTHESIS: the local names; the value of the whole list, with the systems of kinds 0x46 and
// 0x42 counted apart: twice the second, but no more than the first.
// FUNCTION: STARFLEETOP 0x00453cb7
int tIndividualShipSystemList::fn_00453cb7()
{
    float total = 0.0f;
    tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3();
    if (pSystem) {
        // HYPOTHESIS: slot 107's result is declared as a stand-in; the field is tEntityShip's.
        tEntityShip* owner = (tEntityShip*)pSystem->vfunction43()->vfunction108();
        bool found = false;
        float value42 = 0.0f;
        float value46 = 0.0f;
        do {
            float value = (float)pSystem->vfunction17();
            if (pSystem->vfunction14())
                value *= 0.81f;
            else {
                value *= 0.425f;
                if (pSystem->vfunction13() == 0x46) {
                    value46 = value;
                    value = 0.0f;
                }
                else if (pSystem->vfunction13() == 0x42) {
                    value42 = value;
                    value = 0.0f;
                }
                else if (pSystem->vfunction13() == 0x3d)
                    found = true;
            }
            total += value;
            pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem);
        } while (pSystem);
        value42 *= 2.0f;
        if (value42 < value46)
            total += value42;
        else
            total += value46;
        if (found)
            total *= 1.12f;
        if (owner->field_934 == 5)
            total *= 0.825f;
        return (int)(total * 0.0001f);
    }
    return 0;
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

// Slot 29: it takes three arguments (ret 0xc), where slot 30 takes a fourth. The analysis name,
// vfunction30, counts from one.
// HYPOTHESIS: the local names; each system is offered the amount, plus the reserve at param_2
// when it needs more, and returns what it left.
// FUNCTION: STARFLEETOP 0x00453f8a
float tIndividualShipSystemList::vfunction29( float param_1, float* param_2, float param_3 )
{
    (&m410)->vfunction3(0.0f);
    tMinMaxFloat* value = &m4ec;
    field_458 = 0.0f;
    value->vfunction3(0.0f);
    (&m45c)->vfunction3(0.0f);
    (&m4a4)->vfunction3(0.0f);
    (&m434)->vfunction3(0.0f);
    (&m510)->vfunction3(0.0f);
    (&m480)->vfunction3(0.0f);
    (&m4c8)->vfunction3(0.0f);
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem)) {
        if (!pSystem->vfunction15() && pSystem->vfunction10()) {
            float needed = pSystem->vfunction72();
            fn_00453dc4(pSystem, needed);
            bool useReserve;
            float left;
            if (needed > param_1) {
                useReserve = true;
                left = pSystem->vfunction76(param_1 + *param_2, param_3);
            }
            else {
                left = pSystem->vfunction76(param_1, param_3);
                useReserve = false;
            }
            if (needed != 0.0f) {
                float used;
                if (useReserve) {
                    float total = param_1 + *param_2;
                    total -= left;
                    used = total;
                }
                else
                    used = param_1 - left;
                if (used > param_1) {
                    *param_2 -= used - param_1;
                    param_1 = 0.0f;
                }
                else
                    param_1 -= used;
                fn_00453e85(pSystem, used, false);
            }
        }
    }
    return param_1;
}

// Slot 30; the analysis name, vfunction31, counts from one.
// HYPOTHESIS: the local names, as in slot 29. With param_4 set, only the systems whose slot 82
// is true take part; of the systems whose slot 26 is true, only the first is offered anything.
// FUNCTION: STARFLEETOP 0x0045413e
float tIndividualShipSystemList::vfunction30( float param_1, float* param_2, float param_3, bool param_4 )
{
    bool found = false;
    float remaining = param_1;
    for (tIndividualShipSystem* pSystem = (tIndividualShipSystem*)vfunction3(); pSystem; pSystem = (tIndividualShipSystem*)mGetNextListMember(pSystem)) {
        if (!param_4 || param_4 == pSystem->vfunction83()) {
            if (!pSystem->vfunction15() && pSystem->vfunction10() && (!pSystem->vfunction27() || !found)) {
                float needed = pSystem->vfunction70();
                fn_00453dc4(pSystem, needed);
                bool useReserve;
                float left;
                if (needed > param_1) {
                    useReserve = true;
                    left = pSystem->vfunction74(remaining + *param_2, param_3);
                }
                else {
                    useReserve = false;
                    left = pSystem->vfunction74(remaining, param_3);
                }
                if (needed != 0.0f) {
                    float used;
                    if (useReserve) {
                        float total = remaining + *param_2;
                        total -= left;
                        used = total;
                    }
                    else
                        used = remaining - left;
                    if (used > remaining) {
                        *param_2 -= used - remaining;
                        remaining = 0.0f;
                    }
                    else
                        remaining -= used;
                    fn_00453e85(pSystem, used, false);
                }
                if (pSystem->vfunction27() == true)
                    found = true;
            }
            pSystem->vfunction39(param_3);
        }
    }
    return remaining;
}

// FUNCTION: STARFLEETOP 0x00454291
float tIndividualShipSystemList::vfunction32(int param_1)
{
    if (param_1 == 0)
        return m510;
    else if (param_1 == 2)
        return m480;
    else if (param_1 == 3)
        return m4c8;
    return 0.0f;
}

// HYPOTHESIS: slot 28; the local names. m4ec and m410 get the number, m510 and m434 five more.
// FUNCTION: STARFLEETOP 0x004542c4
void tIndividualShipSystemList::vfunction28(int param_1)
{
    float value = (float)param_1;
    (&m4ec)->vfunction4(value);
    float raised = (float)(param_1 + 5);
    (&m510)->vfunction4(raised);
    (&m410)->vfunction4(value);
    (&m434)->vfunction4(raised);
}
