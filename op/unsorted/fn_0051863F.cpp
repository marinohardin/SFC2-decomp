// Unit:      unsorted/fn_0051863F.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

// HYPOTHESIS: the original is a constructor of a class not yet declared; written as a struct.
struct fn_0051863f_Holder
{
    int m0;
    long m4;
    float m8;
    fn_0051863f_Holder(long a, float b, float c);
};

// FUNCTION: STARFLEETOP 0x0051863f
fn_0051863f_Holder::fn_0051863f_Holder(long a, float b, float c)
{
    fn_005248bf(b, c);
    m4 = a;
    m8 = 0.0f;
}

// HYPOTHESIS: the original is a constructor of a class not yet declared; written as a struct.
struct fn_0051872f_Holder
{
    long m0;
    unsigned char m4;
    long m8;
    long mc;
    float m10;
    fn_0051872f_Holder();
};

// FUNCTION: STARFLEETOP 0x0051872f
fn_0051872f_Holder::fn_0051872f_Holder()
{
    m0 = -1;
    m4 = 0xff;
    m10 = 0.0f;
    m8 = 7;
}
