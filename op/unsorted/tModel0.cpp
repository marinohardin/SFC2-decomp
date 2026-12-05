// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: tModel0 probably derives from t3DModel, which is declared only in t3DModel.cpp, so
// no base is declared here. Only the members and virtuals this unit's functions need are
// declared; the virtuals' slots (9, 10, 12 and 14 in the exe) are not reproduced.
class tModel0
{
public:
    virtual void fn_0042e141(unsigned int param_1);
    virtual void fn_0042e150();
    virtual bool fn_0042e155(unsigned int param_1);
    virtual float fn_0042e161();
    virtual float fn_0042e165();

    unsigned int field_04;
    char field_08[0x14];
    unsigned int field_1c;
    char field_20[4];
    float field_24;
    float field_28;
};

// FUNCTION: STARFLEETOP 0x0042e141
void tModel0::fn_0042e141(unsigned int param_1)
{
    field_1c = param_1 | 0x80000000;
}

// FUNCTION: STARFLEETOP 0x0042e150
void tModel0::fn_0042e150()
{
    field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x0042e155
bool tModel0::fn_0042e155(unsigned int param_1)
{
    field_04 = param_1;
    return true;
}

// FUNCTION: STARFLEETOP 0x0042e161
float tModel0::fn_0042e161()
{
    return field_24;
}

// FUNCTION: STARFLEETOP 0x0042e165
float tModel0::fn_0042e165()
{
    return field_28;
}
