// FUNCTION: STARFLEETOP 0x004f0944
float fn_004f0944(float value)
{
    return value / 255.0f;
}

// HYPOTHESIS: a global byte flag; its type and name are unknown.
extern char g_00933af4;

// FUNCTION: STARFLEETOP 0x004f094f
void fn_004f094f()
{
    if (g_00933af4 != 1) {
        g_00933af4 = 1;
    }
}
