// Unit:      unsorted/fn_0051A96A.cpp
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)

void __stdcall fn_005248bf(float, float);

// HYPOTHESIS: the original is a constructor of a class not yet declared; written as a struct.
struct fn_0051a96a_Holder
{
    int m0;
    long m4;
    unsigned char m8;
    fn_0051a96a_Holder(long a, float b, float c);
};

// FUNCTION: STARFLEETOP 0x0051a96a
fn_0051a96a_Holder::fn_0051a96a_Holder(long a, float b, float c)
{
    fn_005248bf(b, c);
    m8 = 0;
    m4 = a;
}
