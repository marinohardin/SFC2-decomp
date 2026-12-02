extern unsigned char g_00c8193c;
void fn_00526101();

// FUNCTION: STARFLEETOP 0x005260dd
void fn_005260dd()
{
    if ((g_00c8193c & 1) == 0) {
        g_00c8193c |= 1;
    }
    fn_00526101();
}
