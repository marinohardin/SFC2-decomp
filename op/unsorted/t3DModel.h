//	t3DModel.h: t3DModel, the abstract base of the 3D model classes.
// Evidence:  class (RTTI: no base, vftable 0x0079842c; original file unknown)

#ifndef t3DModel_h
#define t3DModel_h 1

#include "Tiger/tvectormath.h"

class tStream_BasicFile;
class tView3D;
struct tEntry_0042f918;

// The vftable (15 slots) is the destructor and 14 pure virtual functions, named here after
// tModel0's, the one class found that implements them.
class t3DModel
{
public:
    // body at 0x0042e11d; scalar deleting destructor 0x0042e124. HYPOTHESIS: inline, because
    // ~tModel0 (0x0042e185) and 0x0042e124 store the vtable themselves instead of calling it.
    // The definition is in unsorted/t3DModel.cpp for the two addresses and in unsorted/tModel0.h
    // for the derived class.
    virtual ~t3DModel();
    // slots 1 to 5. HYPOTHESIS: the argument types; each count is what the body's ret gives.
    virtual bool vfunction2(unsigned long end, tStream_BasicFile* stream, tEntry_0042f918* entries, char* strings) = 0;
    virtual void vfunction3(tView3D* param_1, tEntry_0042f918* param_2, float param_3, int param_4) = 0;
    virtual void vfunction4(tView3D* param_1, tEntry_0042f918* param_2, float param_3, float param_4, int param_5) = 0;
    virtual void vfunction5(tView3D* param_1, tEntry_0042f918* param_2, unsigned int param_3, int param_4) = 0;
    virtual void vfunction6(float param_1) = 0;
    // slots 6 to 11.
    virtual unsigned int fn_0042ee67() = 0;
    virtual bool vfunction8(tPoint3* param_1, unsigned int param_2) = 0;
    virtual void fn_0042e141(unsigned int param_1) = 0;
    virtual void fn_0042e150() = 0;
    virtual bool vfunction11(unsigned int param_1, void** param_2, int* param_3, tPoint3** param_4) = 0;
    virtual bool fn_0042e155(unsigned int param_1) = 0;
    // slot 12 (0x00407d08, shared with other classes): returns field_04, which slot 11 sets.
    virtual unsigned int vfunction13() = 0;
    // slots 13 and 14.
    virtual float fn_0042e161() = 0;
    virtual float fn_0042e165() = 0;
};

#endif	// t3DModel_h
