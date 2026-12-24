//	fn_00534950_object.h: the names of the ships of each race, and the table they are read into.
// Evidence:  its functions at 0x00534950 to 0x00534e59 (original name and file unknown)

#ifndef fn_00534950_object_h
#define fn_00534950_object_h 1

#include "Tiger/tstring.h"

class fn_005344a3_object;
class fn_005346f9_object;

// HYPOTHESIS: a 12-byte entry whose constructor is 0x00534ac1; the owner's destructor treats
// the entries as rows of 200 ended by a field_00 of -1 and frees the block at field_04.
class fn_00534ac1_entry
{
public:
    fn_00534ac1_entry();

    long field_00;
    void* field_04;
    // HYPOTHESIS: a float; the constructor stores 1.0f (0x3f800000) here.
    float field_08;
};

// HYPOTHESIS: an object holding a tString, 4800 12-byte entries and the owned
// fn_005344a3_object and fn_005346f9_object instances, each given its own index; the owning
// class is not known.
class fn_00534950_object
{
public:
    fn_00534950_object();
    ~fn_00534950_object();
    void fn_00534ad0();
    void fn_00534b64();
    void fn_00534d2a(int kind, fn_00534ac1_entry* row, char* table);
    int fn_00534d66(char* name);
    tString& fn_00534d93(int kind, long index);
    tString& fn_00534db5(int kind, long index);
    long fn_00534dde(int kind, long index);
    long fn_00534dfd(int kind, long index);
    long fn_00534e23(int kind, long value);
    void fn_00534e42(int kind, bool reset);
    void fn_00534e59(int kind, bool reset);

    tString field_00;
    fn_00534ac1_entry field_28[4800];
    fn_005344a3_object* field_e128[25];
    fn_005346f9_object* field_e18c[10];
    int field_e1b4;	// HYPOTHESIS: never seen used; 0x0052b083 allocates 0xe1b8 bytes for one
};

// The one instance.
extern fn_00534950_object* g_p0096edb0;

#endif	// fn_00534950_object_h
