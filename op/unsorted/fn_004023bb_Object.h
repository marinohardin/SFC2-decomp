//	fn_004023bb_Object.h: the class of the object at 0x008930f8, with the parts it holds.
// Evidence:  its own functions (original class unknown); claimed in unsorted/fn_00402000.cpp

#ifndef fn_004023bb_Object_h
#define fn_004023bb_Object_h 1

#include <string>

// HYPOTHESIS: an object with two int members at +0x20 and +0x24 whose change
// triggers three helper calls; the helpers are not written yet.
class fn_00402407_A;

class fn_004023bb_Sub
{
public:
    int m00;
    int m04;
    int m08;
    void fn_00404044(int a, int b);
    void fn_00402d77(fn_00402407_A* item);
    void fn_00402d77(const std::string& name);
};

// HYPOTHESIS: element of the 0xb8-byte records held between m14 and m18.
class fn_00402407_A
{
public:
    char m00[0x30];
};

class fn_00402407_B
{
public:
    char m00[0x70];
};

class fn_00402407_Item
{
public:
    int m00;
    int m04;
    fn_00402407_A m08;
    int m38;
    char m3c[0xc];
    fn_00402407_B m48;
};

class fn_004023bb_Object
{
public:
    char m00[0x14];
    fn_00402407_Item* m14;
    fn_00402407_Item* m18;
    char m1c[4];
    int m20;
    int m24;
    fn_004023bb_Sub m28;
    void fn_00402407(int a, int b);
    void fn_00402452(int a, int b);
    fn_004023bb_Sub* fn_004023bb(int a, int b);
};

#endif	// fn_004023bb_Object_h
