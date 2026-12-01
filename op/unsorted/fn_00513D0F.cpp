// HYPOTHESIS: the owning class is unknown; the object arrives in ecx.
struct fn_00513d1b_Layout {
    float m00;
    char m04[15];
    char m13[15];
    float m24[15];
    void fn_00513d1b();
};

// FUNCTION: STARFLEETOP 0x00513d1b
void fn_00513d1b_Layout::fn_00513d1b()
{
    m00 = 0.0f;
    for (int i = 0; i < 15; i++) {
        m04[i] = 0;
        m13[i] = (char)0xff;
        m24[i] = 0.0f;
    }
}
