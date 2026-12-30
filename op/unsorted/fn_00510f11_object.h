//	fn_00510f11_object.h: the class 0x00510f11 is claimed on; the object at 0x0096d5d8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00510f11_object_h
#define fn_00510f11_object_h 1

#include "unsorted/fn_00510f11_record.h"

// HYPOTHESIS: class of 0x00510f11; only the members this function touches are known.
class fn_00510f11_object {
public:
    int fn_00510f11(int param_1, int param_2);
    int pad00[4];
    fn_00510f11_record* m10;
    fn_00510f11_record* m14;
};

#endif	// fn_00510f11_object_h
