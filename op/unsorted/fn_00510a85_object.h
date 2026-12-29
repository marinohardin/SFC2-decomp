//	fn_00510a85_object.h: the object the pointer at 0x0096d5d8 names, a queue of voice messages.
// Evidence:  its functions at 0x00510a85 to 0x00510ee6 and calls from tSfcApp3d, the fleet entry
//            and the ship systems (original name and file unknown)

#ifndef fn_00510a85_object_h
#define fn_00510a85_object_h 1

#include "unsorted/fn_005d6a72_list.h"

// HYPOTHESIS: a sub-object at +0xc of the class below, two dwords wide.
class fn_00511007_object {
public:
    void fn_00511007(int param);
    int m00;
    int m04;
};

// HYPOTHESIS: only the members its functions touch are known. It starts with the list
// 0x005d6a72 destroys: the head at +4 and the count at +8.
class fn_00510a85_object {
public:
    fn_00510a85_object();
    ~fn_00510a85_object();
    void fn_00510aa6(int param);
    char fn_00510e00();
    char fn_00510e08(int param_1);
    char fn_00510e29(int param_1);
    char fn_00510e4a(int param_1);
    bool fn_00510e75(int param_1);
    void fn_00510c00(int param);
    void fn_00510a85(int param);
    void fn_00510af7();
    void fn_00510b1b();
    void fn_00510b46();
    void fn_00510b55();
    void fn_00510d8f();
    bool fn_00510e82();
    bool fn_00510ebb();
    bool fn_00510ee6();
    void fn_004adc89(); // HYPOTHESIS: the call passes this in ecx; which class owns 0x004adc89 is unknown
    int m00;
    fn_005d6a72_list* m04;
    int m08;
    fn_00511007_object m0c;
    int m14;
    int pad18[2];
    int m20;
    char m24;
    int m28;
    int m2c;
    char m30;
    char m31;
    int m34;
};

extern fn_00510a85_object *g_p0096d5d8;

#endif // fn_00510a85_object_h
