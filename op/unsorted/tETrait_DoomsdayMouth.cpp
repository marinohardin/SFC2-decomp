//	tETrait_DoomsdayMouth.cpp: functions of tETrait_DoomsdayMouth.
// Evidence:  class (RTTI; original file unknown)

// HYPOTHESIS: the class derives from tETrait, which is declared only inside
// unsorted/fn_0043665C.cpp; only the slots up to the one defined here are declared.
class tETrait_DoomsdayMouth
{
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual int vfunction5(int param_1, int* param_2, int param_3);
    virtual const char* vfunction6();

    // HYPOTHESIS: the bytes before offset 0x18 are members of the base class.
    char unknown_4[0x14];
    // HYPOTHESIS: three dword values; their meaning and type are unknown.
    int field_18;
    int field_1c;
    int field_20;
};

// HYPOTHESIS: a pointer to the string "tETrait_DoomsdayMouth", the class's name.
extern const char* g_0085ad18;

// FUNCTION: STARFLEETOP 0x00536469
const char* tETrait_DoomsdayMouth::vfunction6()
{
    return g_0085ad18;
}

// FUNCTION: STARFLEETOP 0x005364c5
int tETrait_DoomsdayMouth::vfunction5(int param_1, int* param_2, int param_3)
{
    switch (param_1)
    {
    case 1:
        field_18 = param_2[0];
        field_1c = param_2[1];
        field_20 = param_2[2];
        break;
    }
    return 1;
}
