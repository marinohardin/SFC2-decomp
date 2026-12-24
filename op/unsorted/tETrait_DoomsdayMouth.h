//	tETrait_DoomsdayMouth.h: tETrait_DoomsdayMouth.
#ifndef tETrait_DoomsdayMouth_h
#define tETrait_DoomsdayMouth_h 1

// HYPOTHESIS: the class derives from tETrait (unsorted/tETrait.h). It is declared on its own
// here, slot by slot as tETrait is (slot N is vfunctionN+1), because vfunction5 below keeps other
// parameter types than the base's (int, tPoint3 *, float *).
class tETrait_DoomsdayMouth
{
public:
    // 0x00536419.
    tETrait_DoomsdayMouth();

    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3(void *a);
    virtual void vfunction4();
    virtual int vfunction5(int param_1, int* param_2, int param_3);
    virtual const char* vfunction6();
    virtual void vfunction7(int value);
    virtual long vfunction8();

    // HYPOTHESIS: the bytes before offset 0x18 are members of the base class.
    char unknown_4[0x14];
    // HYPOTHESIS: three dword values; their meaning and type are unknown.
    int field_18;
    int field_1c;
    int field_20;
    // HYPOTHESIS: the creator (0x00536938) allocates 0x28 bytes; the last dword is not known.
    int field_24;
};

#endif
