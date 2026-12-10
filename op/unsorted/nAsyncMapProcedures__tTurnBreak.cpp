#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"


// HYPOTHESIS: the owner of 0x005bbbcb, the object at tTurnBreak +0xb0, is not recovered.
class fn_005bbbcb_Object
{
public:
    bool fn_005bbbcb(c_004280f1* param_1);
};

namespace nAsyncMapProcedures { class tTurnBreak : public nSwitch::tAsyncProcedure
{
public:
    void fn_005b46d2();
    int fn_005b4775(int32u param_1);
    void fn_005b49ab();

private:
    // HYPOTHESIS: base and member layout inferred from constructor 0x005b4368,
    // vtable 0x007b4144 and the 0xc4-byte object size.
    char field_44[0x08];
    tSmartPtr<tObject_005d3679> field_4c;
    tPoliticalTensionMatrix field_50;
    fn_005bbbcb_Object* field_b0;
    // HYPOTHESIS: a turn announcement, as at +0x9c of the economy server's tTurnBreak.
    char field_b4[0x10];
};

// FUNCTION: STARFLEETOP 0x005b46d2
void nAsyncMapProcedures::tTurnBreak::fn_005b46d2()
{
    typedef tPoliticalTensionMatrix::tPoliticalTensionVector tVector;
    typedef tVector::tPoliticalTension tTension;
    std::vector<tVector>& vectors = field_50.field_0x48;

    for (std::vector<tVector>::iterator row = vectors.begin(); row != vectors.end(); ++row) {
        const int adjustment = fn_005b4775(row->field_0xc);

        for (std::vector<tTension>::iterator entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            entry->field_0x10 -= adjustment;
            if (static_cast<int>(entry->field_0x10) < 0)
                entry->field_0x10 = 0;
        }
    }

    for (row = vectors.begin(); row != vectors.end(); ++row) {
        int maximum = 0;
        for (std::vector<tTension>::iterator entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            const int tension = entry->field_0x10;
            if (tension > maximum)
                maximum = tension;
        }
        // HYPOTHESIS: 0.0 models the x87 comparison against a double.
        for (entry = row->field_0x10.begin();
             entry != row->field_0x10.end(); ++entry) {
            const float ratio = maximum > 0.0
                ? static_cast<float>(static_cast<int>(entry->field_0x10)) / maximum : 0.0f;
            *reinterpret_cast<float*>(&entry->field_0x14) = ratio; // HYPOTHESIS: fstp writes a float into the slot declared int32u.
        }
    }
}

// FUNCTION: STARFLEETOP 0x005b49ab
void nAsyncMapProcedures::tTurnBreak::fn_005b49ab()
{
    fn_00719050();

    // HYPOTHESIS: 0x0055e60f is a folded accessor, known in the symbol table under another class.
    if (field_b0->fn_005bbbcb(reinterpret_cast<c_00427db2*>(field_b4)->fn_0055e60f()))
        field_1c->fn_00714000(field_4c.Get(), 0x1c, NULL);
}

}
