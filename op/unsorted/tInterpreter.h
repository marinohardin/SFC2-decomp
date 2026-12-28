//	tInterpreter.h
//
//	The script interpreter.
//
#if !defined( tInterpreter_h )
#define tInterpreter_h

#include "Tiger/tstring.h"

// RTTI at vftable 0x007b7dd8 identifies tInterpreter with no base. The allocation
// at 0x0067f21b is 0xff0 bytes, followed by the constructor call at 0x0067f24a.
// HYPOTHESIS: a stack of 32-bit words holding integers and tString pointers.
// 0x00680550 and 0x00680570 index +0x1c by four times the count at +0xfc0.
// 0x00680480 reads a byte through +8 and advances the index at +0xfe4.
// HYPOTHESIS: the object the interpreter is made for; 0x0067d930 is called on it and returns a
// 16-bit value. Its class is not known.
class c_tInterpreter_Owner
{
public:
    unsigned short fn_0067d930();

    char field_00[0x48];
    int field_48;    // HYPOTHESIS: the id 0x0067d930 looks up
};

// HYPOTHESIS: what a run of the interpreter answers; 0x0067f090 copies it as six words and reads
// the state (0 to 4), the address of the words at +8 and the word at +0x14.
struct tInterpreter_Result
{
    int field_00;
    int field_04;
    int field_08[3];
    int field_14;
};

#ifdef TINTERPRETER_FN_00680710
class tObjBase;
class tNotifier;
#endif

class tInterpreter
{
    friend class tMachine;    // HYPOTHESIS: 0x0067f090 numbers the interpreter it makes (+4)
public:
    tInterpreter( c_tInterpreter_Owner *owner, int a, unsigned char *code );
    virtual ~tInterpreter();  // deleting form at 0x00682bf0
    void* scalar_deleting_destructor(unsigned char flags);
    int fn_00680480();
    void fn_00680550( int value ) throw();    // MATCH-ONLY: throw(), as when VC6 has seen the body: 0x00680650 keeps no state store before the call
    int fn_00680570();
    unsigned short fn_006804a0();    // HYPOTHESIS: reads two bytes of the code, high first
    int fn_006804d0();    // HYPOTHESIS: reads four bytes of the code, high first
    char *fn_00680520();    // HYPOTHESIS: reads a string of the code
    tInterpreter_Result fn_00680590();    // HYPOTHESIS: stops the code here and answers state 4
    tInterpreter_Result fn_006805d0();    // HYPOTHESIS: goes on where the code stopped
    void fn_00680650( int wanted );    // HYPOTHESIS: makes the type on top of the stack the wanted one
    tInterpreter_Result fn_00680710( int start, int value );    // HYPOTHESIS: runs the code from an offset

    iTruth fn_00681aa0( int op, tString *right, tString *left );
    void fn_00681d60( int op );
#ifdef TINTERPRETER_FN_00680710	// MATCH-ONLY: declared only in the unit that calls them, tNotifiee.cpp
    void fn_00681c20( int op );    // HYPOTHESIS: runs one of the group of codes it is given
    void fn_006825b0( int op );    // HYPOTHESIS: the same for the byte that follows the code
    bool fn_00681fa0( tObjBase *object, int op, const tString &name );    // HYPOTHESIS: reads or sets an object's member by its name
    bool fn_006822c0( tNotifier *connector, int op );    // HYPOTHESIS: the same for the value object a name is connected to
#endif

private:
    int field_04;    // HYPOTHESIS: not read by any function written so far
    unsigned char *field_08;    // HYPOTHESIS: the code 0x00680480 reads
    int field_0C;
    int field_10;
    unsigned char field_14;    // HYPOTHESIS: set while the code is stopped
    int field_18;    // HYPOTHESIS: where it stopped
    int field_1C[0x3e9];    // HYPOTHESIS: the stack, up to +0xfc0
    int field_FC0;    // the number of words on the stack
    int field_FC4;    // HYPOTHESIS: not read by any function written so far
    c_tInterpreter_Owner *field_FC8;
    tInterpreter_Result field_FCC;
    int field_FE4;    // HYPOTHESIS: the index into the code
    int field_FE8;
    int field_FEC;    // HYPOTHESIS: a 16-bit value of the code, cleared when a run starts
};

// HYPOTHESIS: the destructor body is empty and inline: the deleting destructor ends with only
// this class's vftable store.
inline tInterpreter::~tInterpreter()
{
}

typedef char tInterpreter_size_is_0xff0[sizeof(tInterpreter) == 0xff0 ? 1 : -1];

#endif
