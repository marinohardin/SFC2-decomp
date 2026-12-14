// Unit:      unsorted/t3DModel.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the virtual destructor is declared; the class's other virtuals and its
// members are not needed by the functions of this unit.
class t3DModel
{
public:
    virtual ~t3DModel();
};

// HYPOTHESIS: the original defined this destructor inline, because the deleting destructor at
// 0x0042e124 has its vtable store inlined; the out-of-line copy would then come from a use in a
// derived class (the tModel0 constructor at 0x0042def5 sits directly before this pair) that is
// not written yet. Until then 0x0042e124 calls this copy instead of storing the vtable inline.
// MATCH-ONLY: defined without inline so that the out-of-line copy is emitted.
// FUNCTION: STARFLEETOP 0x0042e124
// FUNCTION: STARFLEETOP 0x0042e11d
t3DModel::~t3DModel()
{
}
