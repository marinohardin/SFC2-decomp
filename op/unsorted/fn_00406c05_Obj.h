//	fn_00406c05_Obj.h: a ship list column, as 0x00406c05 calls its parser.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00406c05_Obj_h
#define fn_00406c05_Obj_h 1

#include <string>
#include "unsorted/fn_00406c05_Source.h"

// HYPOTHESIS: the callbacks' receiver class is unknown.
class fn_00406c05_Target
{
public:
    int m0;
};

typedef bool (fn_00406c05_Source::*fn_00406c05_Cb0)(int, const char*);
typedef bool (fn_00406c05_Source::*fn_00406c05_Cb1)(int, const char*, int, int);
typedef void (fn_00406c05_Target::*fn_00406c05_Cb2)(float);
typedef void (fn_00406c05_Target::*fn_00406c05_Cb3)(int);
typedef void (fn_00406c05_Target::*fn_00406c05_Cb4)(const char*);

// HYPOTHESIS: a class holding a std::string, a kind selector and callbacks taking parsed arguments; the original type is unknown.
class fn_00406c05_Obj
{
public:
    bool fn_00406c05(fn_00406c05_Source* a, fn_00406c05_Target* b, const char* s);
    std::string m0;
    int m10;
    fn_00406c05_Cb0 m14;
    fn_00406c05_Cb1 m18;
    int m1c;
    int m20;
    fn_00406c05_Cb2 m24;
    float m28;
    fn_00406c05_Cb3 m2c;
    int m30;
    fn_00406c05_Cb4 m34;
};

#endif // fn_00406c05_Obj_h
