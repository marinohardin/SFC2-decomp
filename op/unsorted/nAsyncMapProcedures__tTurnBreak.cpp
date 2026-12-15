#include "Switch/AsyncProcedure.h"
#include "unsorted/tPoliticalTensionMatrix.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tTakeCensusRequest.h; empty lines keep the line numbers.















#include "unsorted/nStoredProcedureArguments__tMoveAIRequest.h"
// The class is in unsorted/nStoredProcedureArguments__tMoveAIRequest.h; empty lines keep the line numbers.









#include "unsorted/nAsyncMapProcedures__tTurnBreak.h"
// The class is in unsorted/nAsyncMapProcedures__tTurnBreak.h; empty lines keep the line numbers.





namespace nAsyncMapProcedures {



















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
