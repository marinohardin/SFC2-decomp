//	fn_005344a3_object.h: twenty slots of names and the table of ranks set after them.
// Evidence:  its functions at 0x005344a3 to 0x005346d9 (original name and file unknown)

#ifndef fn_005344a3_object_h
#define fn_005344a3_object_h 1

#include "Tiger/tstring.h"

class fn_0053440f_object;
class fn_0053462c_entry;

// HYPOTHESIS: a constructor of an object holding a tString, the long it is given and twenty
// fn_0053440f_object pointers, filled from the last; the owning class is not known.
class fn_005344a3_object
{
public:
    fn_005344a3_object(long value);
    ~fn_005344a3_object();
    // HYPOTHESIS: the argument's first long selects the slot it is handed to.
    void fn_0053455b(long* value);
    int fn_0053456e(char* name);
    void fn_00534622(fn_0053462c_entry* value);
    tString& fn_0053462c(long index);
    tString& fn_00534647(long index);
    long fn_00534690(long index);
    long fn_005346a0(long index);
    long fn_005346d9(long value);

    tString field_00;
    long field_28;
    fn_0053440f_object* field_2c[20];
    // HYPOTHESIS: an array of 12-byte entries directly after the slots, set by 0x00534622 and
    // indexed by 0x0053462c.
    fn_0053462c_entry* field_7c;
};

#endif	// fn_005344a3_object_h
