#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments
{
    // Name from the exe's RTTI; 0x1c bytes in 0x005b48c5's frame.
    class tTakeCensusRequest : public nSwitch::tRequestWithResponse
    {
    public:
        // HYPOTHESIS: the parameters' meanings are not recovered.
        tTakeCensusRequest(tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, int32 param_3);
        virtual ~tTakeCensusRequest();

        virtual void StreamOut(nDataStore::tOutput& output) const;
        virtual void StreamIn(nDataStore::tInput& input);

    private:
        int8u field_18[0x4];
    };

    // Name from the exe's RTTI; 0x18 bytes in 0x005b493a's frame.
    class tMoveAIRequest : public nSwitch::tRequestWithResponse
    {
    public:
        tMoveAIRequest(tSmartPtr<tObject_005d3679> replyAddress);
        virtual ~tMoveAIRequest();

        virtual void StreamOut(nDataStore::tOutput& output) const;
        virtual void StreamIn(nDataStore::tInput& input);
    };
}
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
    void fn_005b48c5();
    void fn_005b493a();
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

// FUNCTION: STARFLEETOP 0x005b48c5
void nAsyncMapProcedures::tTurnBreak::fn_005b48c5()
{
    fn_00719050();

    // HYPOTHESIS: written with AsyncProcedure.h's declarations, as the other procedures are; the
    // symbol table has 0x00719490 as tThreadPool::GetThreadCount, a getter without arguments.
    nStoredProcedureArguments::tTakeCensusRequest request(fn_00719490(fn_00719580(4)), -1, -1);
    field_1c->fn_00714020(field_4c.Get(), 0xf, &request);
}

// FUNCTION: STARFLEETOP 0x005b493a
void nAsyncMapProcedures::tTurnBreak::fn_005b493a()
{
    fn_00719050();

    // HYPOTHESIS: written with AsyncProcedure.h's declarations, as in 0x005b48c5.
    nStoredProcedureArguments::tMoveAIRequest request(fn_00719490(fn_00719580(5)));
    field_1c->fn_00714020(field_4c.Get(), 0x10, &request);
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
