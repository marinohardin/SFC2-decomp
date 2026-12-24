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
class tInterpreter
{
public:
    virtual ~tInterpreter();  // deleting form at 0x00682bf0
    void* scalar_deleting_destructor(unsigned char flags);
    int fn_00680480();
    void fn_00680550( int value );
    int fn_00680570();

    iTruth fn_00681aa0( int op, tString *right, tString *left );
    void fn_00681d60( int op );

private:
    char field_04[0xff0 - 4];
};

typedef char tInterpreter_size_is_0xff0[sizeof(tInterpreter) == 0xff0 ? 1 : -1];

#endif
