extern char *data_00853910[];
extern char data_00924f58[];
void __cdecl fn_007364c0(char *, const char *);

// FUNCTION: STARFLEETOP 0x004be81f
void __cdecl fn_004be81f(int value)
{
    if (value > -2 && value < 18)
        fn_007364c0(data_00924f58, data_00853910[value]);
    else
        data_00924f58[0] = 0;
}

// HYPOTHESIS: fields are named for offsets observed in 0x004bea49.
class t_004bea49 {
public:
    char pad_00[8];
    float field_08;
    float field_0c;
    char pad_10[12];
    char field_1c;
    char pad_1d[3];
    double field_20;
    char field_28;
    char field_29;
    void fn_004bea49();
};
extern double data_00c7c148;

#include "unsorted/tObject_004c2669_slot.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/tUIStage.h"

extern tUIStage g_0092e4a0;
extern c_00c690d0_Object *g_00c690d0;

// HYPOTHESIS: moves the control towards its target by its velocity and the time passed. The
// original pushes ebx and edi after the first fmul; here they come before it.
// FUNCTION: STARFLEETOP 0x004be8f0
bool tObject_004c2669_slot::fn_004be8f0()
{
    if (!m_b1c && m_n18) {
        float elapsed = (float)(data_00c7c148 - m_d20) * 0.00001f;
        m_f00 += (int)(elapsed * m_f08);
        m_f04 += (int)(elapsed * m_f0c);
        fn_004be969();
        m_n18->vfunction7((int)m_f00, (int)m_f04);
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x004be969
void tObject_004c2669_slot::fn_004be969()
{
    float left = 0.0f;
    float speed = 0.0f;
    if (m_b28) {
        left = m_f00 - m_f10;
        speed = m_f08;
    }
    if (m_b29) {
        left = m_f04 - m_f14;
        speed = m_f0c;
    }
    if (speed > 0.0f && left > 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    } else if (speed < 0.0f && left < 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    } else if (left == 0.0f) {
        m_b1c = 1;
        m_f00 = m_f10;
        m_f04 = m_f14;
    }
}

// FUNCTION: STARFLEETOP 0x004be9e7
bool tObject_004c2669_slot::fn_004be9e7(const char *pszName)
{
    int id = (int)g_0092e4a0.fn_004d4687((long)pszName);
    m_n18 = g_00c690d0 ? g_00c690d0->fn_00674750(id) : 0;
    if (!m_n18) {
        if (g_00c690d0)
            g_00c690d0->fn_00674250(id);
        m_n18 = g_00c690d0 ? g_00c690d0->fn_00674750(id) : 0;
    }
    return m_n18 == 0 ? false : true;
}

// FUNCTION: STARFLEETOP 0x004bea49
void t_004bea49::fn_004bea49()
{
    field_28 = 0;
    field_29 = 0;
    field_1c = 0;
    if (field_08 != 0.0f)
        field_28 = 1;
    if (field_0c != 0.0f)
        field_29 = 1;
    field_20 = data_00c7c148;
}

#define TVARBUTTONGROUP_WITH_BASES	// MATCH-ONLY: see the header
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: a factory for tVarButtonGroup; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004beaba
tVarButtonGroup *fn_004beaba()
{
	return new tVarButtonGroup;
}

// FUNCTION: STARFLEETOP 0x004beaef
tVarButtonGroup::tVarButtonGroup()
{
	field_40 |= 8;
}

// The destructor is the implicit one: it stores no vftable.
// FUNCTION: STARFLEETOP 0x004beb6f ??_GtVarButtonGroup@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004beb8b ??1tVarButtonGroup@@UAE@XZ
