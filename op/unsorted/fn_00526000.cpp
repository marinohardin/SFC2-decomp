extern unsigned char g_00c8193c;
#include <stdlib.h>
void fn_00526101();
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005260dd
void fn_005260dd()
{
    if ((g_00c8193c & 1) == 0) {
        g_00c8193c |= 1;
    }
    fn_00526101();
}

// FUNCTION: STARFLEETOP 0x00526101
void fn_00526101()
{
    atexit(fn_004bd431);
}
