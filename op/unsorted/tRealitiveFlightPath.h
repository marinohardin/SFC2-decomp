//	tRealitiveFlightPath.h: tRealitiveFlightPath and the types of its members.

#ifndef tRealitiveFlightPath_h
#define tRealitiveFlightPath_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tShipFlightPath.h"

// HYPOTHESIS: class unknown; layout taken from the stores, and from the loads in 0x0052628e and
// 0x005263a3 (three angles at +4, +0xc and +0xe).
class fn_00526128_Type {
public:
    float m0;
    short m4;
    long m8;
    short mc;
    short me;
    // MATCH-ONLY: 0x00526128 returns this, so it is probably the constructor itself; it is claimed
    // under another name, and this inline one makes an array of the class call it.
    fn_00526128_Type() { fn_00526128(); }
    fn_00526128_Type* fn_00526128();
};

// HYPOTHESIS: the base class, the member types and names, and an inline, non-virtual destructor
// (what the deletes in 0x005289c4 and 0x005289fc need); the vtable is at 0x007b03a4, and the
// virtual's name and signature are unknown.
class tRealitiveFlightPath : public tShipFlightPath
{
public:
    tRealitiveFlightPath(const tShipFlightPath* a, const tShipFlightPath* b, float c);
    // HYPOTHESIS: 0x00526214; the point is passed by value.
    tRealitiveFlightPath(const tShipFlightPath* a, tPoint3 p, float c);
    ~tRealitiveFlightPath() {}
    virtual bool vfunction1(class tView3D* view);
    virtual void vfunction2();
    // HYPOTHESIS: a member because 0x00526a77 calls it with its this.
    void fn_00526b55();
    // HYPOTHESIS: members because 0x00526b55 calls both with its this; the signatures follow that.
    unsigned char fn_0052702f(const tShipFlightPath* a, const tShipFlightPath* b);
    void fn_00526de4();
    // HYPOTHESIS: a member because 0x0052702f calls it with its this; the angle is pushed unextended.
    void fn_00526fa0(tPoint3 origin, short angle, tPoint3* point, unsigned short* heading);
    short fn_0052628e(float a);
    // HYPOTHESIS: 0x00529485 passes its first argument through; not yet matched.
    float fn_00527570(float &a);
    // HYPOTHESIS: 0x005294aa passes its two references through; not yet matched.
    void fn_00527437(float &a, float &b);
    short fn_005263a3(float a, unsigned char index, long id);
    // HYPOTHESIS: these four are members because each is called with the path as its this; the
    // argument types follow the pushes in 0x00526514 and 0x005265e8.
    float fn_00526514(float a, short* b);
    float fn_005265e8(float a, short* b);
    float fn_005266e8(long id, unsigned char index, short* angle, long d);
    // HYPOTHESIS: 0x005267d4 and 0x0052687f are members because they read the path through this.
    float fn_005267d4(float a, float b);
    float fn_0052687f(float a, float b, unsigned char index);
    short fn_00527417(short a, short b, int* c);
    bool m878;
    long m87c;
    long m880;
    long m884;
    bool m888;
    tPoint3 m889;
    short m896;
    fn_00526128_Type m898[24];
    float ma18;
    float ma1c;
};

#endif	// tRealitiveFlightPath_h
