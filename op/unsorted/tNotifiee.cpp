#include "Tiger/tstring.h"

#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;
// HYPOTHESIS: the release diagnostic at 0x006c9980 takes the same format and
// argument as the tSay call immediately following it.
void fn_006c9980( const char *message, ... );

// RTTI at vftable 0x007b7dd8 identifies tInterpreter with no base. The allocation
// at 0x0067f21b is 0xff0 bytes, followed by the constructor call at 0x0067f24a.
// HYPOTHESIS: a stack of 32-bit words holding integers and tString pointers.
// 0x00680550 and 0x00680570 index +0x1c by four times the count at +0xfc0.
// 0x00680480 reads a byte through +8 and advances the index at +0xfe4.
class tInterpreter
{
public:
    virtual ~tInterpreter();  // deleting form at 0x00682bf0
    int fn_00680480();
    void fn_00680550( int value );
    int fn_00680570();

    iTruth fn_00681aa0( int op, tString *right, tString *left );

private:
    char field_04[0xff0 - 4];
};

typedef char tInterpreter_size_is_0xff0[sizeof(tInterpreter) == 0xff0 ? 1 : -1];

// FUNCTION: STARFLEETOP 0x00681aa0
iTruth tInterpreter::fn_00681aa0( int op, tString *right, tString *left )
{
    if ( op != 0 ) {
        if ( op > 3 && op <= 6 ) {
            if ( right && left ) {
                switch ( op ) {
                    case 4: fn_00680550( *right == *left ); break;
                    case 5: fn_00680550( *left < *right ); break;
                    case 6: fn_00680550( *right < *left ); break;
                }
            }
            else {
                fn_00680550( 0 );
            }
            delete right;
            delete left;
        }
        else {
            if ( !g_00c69414 ) {
                const char *message = "bad tString op: %d\n";
                fn_006c9980( message, op );
                g_00c693a0.mSay( message, op );
            }
            if ( !right ) {
                right = left;
            }
            else {
                delete left;
            }
            if ( !right ) {
                right = new tString;
            }
            fn_00680550( (int)right );
            return 0;
        }
    }
    else {
        if ( left && right ) {
            *left += *right;
        }
        fn_00680550( (int)left );
        delete right;
    }
    return 1;
}

// FUNCTION: STARFLEETOP 0x006824c0
bool fn_006824c0( tString &name, tString &prefix, tString &suffix )
{
	int32 split = name.find( ".", 0 );
	int32 length = name.mStrLen();
	if ( split < 0 )
	{
		prefix = name;
		suffix = "";
		return false;
	}

	prefix = name.substr( 0, split );
	suffix = name.substr( split + 1, length - split );
	return true;
}
