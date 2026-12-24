//	fn_0045849e_Object.h: the class of the object at 0x0090b670 (fn_00458000.cpp defines both).
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045849e_Object_h
#define fn_0045849e_Object_h 1

class tBasicFile;

// HYPOTHESIS: a constructor (it returns `this`) of a class the exe gives no name; the types of
// its members are guesses, and the second one is not touched here. fn_004584ad compares the
// first with 2 and closes and disposes of the third as a file.
class fn_0045849e_Object
{
public:
    fn_0045849e_Object();
    void fn_004584ad();
    bool fn_00458562(const char* aName);	// HYPOTHESIS: 0x00434439 passes a recording's file name and keeps al
    int fn_004584d9(const char* a1, const char* a2, const char* a3, long a4);
    int fn_0045860b();
    void fn_00458648(unsigned long* size, char* buffer);
    void fn_00458687(unsigned long* size, char* buffer);
    int fn_004586b6();
    ~fn_0045849e_Object();
    long m00;
    long m04;
    tBasicFile* m08;
};

extern fn_0045849e_Object g_0090b670;

#endif	// fn_0045849e_Object_h
