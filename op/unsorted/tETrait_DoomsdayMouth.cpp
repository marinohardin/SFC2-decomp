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
    virtual void vfunction5();
    virtual const char* vfunction6();
};

// HYPOTHESIS: a pointer to the string "tETrait_DoomsdayMouth", the class's name.
extern const char* g_0085ad18;

// FUNCTION: STARFLEETOP 0x00536469
const char* tETrait_DoomsdayMouth::vfunction6()
{
    return g_0085ad18;
}
