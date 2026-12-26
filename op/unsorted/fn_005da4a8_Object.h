// fn_005da4a8_Object.h: the object of tPatch.h under the name its members were claimed with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005da4a8_Object_h
#define fn_005da4a8_Object_h 1

#include <string>

typedef std::string fn_005da3d9_String;

// HYPOTHESIS: the two owned objects; only their first two virtual slots are known.
class fn_005da3d9_Owned
{
public:
    virtual ~fn_005da3d9_Owned();
    virtual void fn_005da44a_slot1(int, int, void*, int);
};

// HYPOTHESIS: the object 0x005da4a8 is called on; the table gives no class for it. The five
// stack arguments are passed through unchanged and their types are not known. It is taken to
// be the class of 0x005da3d9 and 0x005da44a too: 0x005da44a passes its this to 0x005da502.
class fn_005da4a8_Object
{
public:
    ~fn_005da4a8_Object();
    void fn_005da44a();
    void fn_005da4a8(int, int, int, int, int);

    bool field_00;
    bool field_01;
    bool field_02;
    fn_005da3d9_String field_04;
    fn_005da3d9_String field_14;
    int field_24;
    fn_005da3d9_String field_28;
    unsigned long field_38;
    fn_005da3d9_Owned* field_3c;
    fn_005da3d9_Owned* field_40;
};

#endif	// fn_005da4a8_Object_h
