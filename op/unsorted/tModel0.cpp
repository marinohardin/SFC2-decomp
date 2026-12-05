// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: tModel0 probably derives from t3DModel, which is declared only in t3DModel.cpp, so
// no base is declared here. Only the members and virtuals this unit's functions need are
// declared; the virtual's slot (9 in the exe) is not reproduced.
class tModel0
{
public:
    virtual void fn_0042e141(unsigned int param_1);

    char field_04[0x18];
    unsigned int field_1c;
};

// FUNCTION: STARFLEETOP 0x0042e141
void tModel0::fn_0042e141(unsigned int param_1)
{
    field_1c = param_1 | 0x80000000;
}
