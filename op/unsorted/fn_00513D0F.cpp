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

struct fn_00513d44_Layout {
    char m00;
    char m01;
    float m04;
    float m08;
    unsigned char m0c;
    fn_00513d44_Layout* fn_00513d44();
    fn_00513d44_Layout* fn_00513d5c(char a, float b, float c, unsigned char d, char e);
};

// HYPOTHESIS: owning class unknown; the object arrives in ecx and is returned.
// FUNCTION: STARFLEETOP 0x00513d44
fn_00513d44_Layout* fn_00513d44_Layout::fn_00513d44()
{
    m00 = 0;
    m01 = 0;
    m04 = 0.0f;
    m0c = 0xff;
    m08 = 0.0f;
    return this;
}

// HYPOTHESIS: same layout as 0x00513d44; parameter types guessed from the stores.
// FUNCTION: STARFLEETOP 0x00513d5c
fn_00513d44_Layout* fn_00513d44_Layout::fn_00513d5c(char a, float b, float c, unsigned char d, char e)
{
    m00 = e;
    m01 = a;
    m04 = b;
    m08 = c;
    m0c = d;
    return this;
}
