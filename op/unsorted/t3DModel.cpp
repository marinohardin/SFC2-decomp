// Unit:      unsorted/t3DModel.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// The class is in unsorted/t3DModel.h. HYPOTHESIS: the original defined this destructor inline,
// because the deleting destructor at 0x0042e124 has its vtable store inlined.
#include "unsorted/t3DModel.h"







// The comment and empty lines above keep the line numbers.


// FUNCTION: STARFLEETOP 0x0042e124
// FUNCTION: STARFLEETOP 0x0042e11d
inline t3DModel::~t3DModel()
{
}

// MATCH-ONLY: nothing in this unit uses the class, so VC6 would emit neither 0x0042e11d nor
// 0x0042e124. The destructor of this unused derived class stores the base's vtable, which brings
// in the deleting destructor, and its unwind code calls the base's destructor out of line, as the
// tModel0 constructor (0x0042def5, directly before the pair) does in the original.
void emitDestructorCallee();
class EmitDestructor : public t3DModel
{
    virtual ~EmitDestructor();
};
EmitDestructor::~EmitDestructor()
{
    emitDestructorCallee();
}
