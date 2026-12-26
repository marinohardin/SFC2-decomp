//	fn_0040499a_Obj.h: the stand-in for the library's filebuf that 0x0040499a (its _Init) is claimed on.
// Evidence:  calls (the library's own class; the claim cannot use its name)

#ifndef fn_0040499a_Obj_h
#define fn_0040499a_Obj_h 1

#include <locale>

class fn_0040499a_Obj
{
public:
    void fn_0040499a(char** _P, int _M);
    void fn_00404b1c();
    char pad0[0x0c];
    char** m0c;
    char** m10;
    char pad14[0x08];
    char** m1c;
    char** m20;
    char pad24[0x08];
    char** m2c;
    char** m30;
    char pad34[0x04];
    int m38;
    int m3c;
    int m40;
    int m44;
    bool m48;
    char pad49[0x03];
    std::locale m4c;
    char** m50;
};

#endif	// fn_0040499a_Obj_h
