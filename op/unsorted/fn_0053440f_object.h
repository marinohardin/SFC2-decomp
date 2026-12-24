//	fn_0053440f_object.h: moved from unsorted/fn_0053434B.cpp so that another unit can use it.

#ifndef fn_0053440f_object_h
#define fn_0053440f_object_h 1

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: a constructor of an object whose first member is a std::vector (the allocator byte
// copied from an uninitialised default argument, then three zeroed pointers); the owning class
// and the element type are not known.
class fn_0053440f_object
{
public:
    fn_0053440f_object();
    ~fn_0053440f_object();
    // HYPOTHESIS: a member taking no arguments, called first by the destructor.
    void fn_005ff7ac();
    void fn_00534454(void* value);
    int fn_00534461(char* name);

    fn_005717f7_vector field_00;
};

#endif // fn_0053440f_object_h
