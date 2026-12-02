// Unit:      unsorted/fn_00527000.cpp
// Functions: 0x00527908 to 0x00527c83, 16 in op/UNITS.tsv

// HYPOTHESIS: the class is unknown; the callee works on this and the address of the member at +0x48 is returned.
class fn_00527958_Holder
{
public:
    char pad[0x3c];
    int m3c;
    char pad2[0x08];
    int m48;
    void fn_00527972();
    int* fn_00527958();
    int* fn_00527965();
};

// FUNCTION: STARFLEETOP 0x00527958
int* fn_00527958_Holder::fn_00527958()
{
    fn_00527972();
    return &m48;
}

// FUNCTION: STARFLEETOP 0x00527965
int* fn_00527958_Holder::fn_00527965()
{
    fn_00527972();
    return &m3c;
}

// HYPOTHESIS: the class is unknown; only the member at +0x10 is used.
class fn_00527a2c_Holder
{
public:
    char pad[0x10];
    float m10;
    char pad2[0x20];
    int m34;
    void fn_005279d0(int a, float b);
    int fn_00527a2c(int param_1);
    float* fn_00527c51(float* param_1);
};

// FUNCTION: STARFLEETOP 0x00527a2c
int fn_00527a2c_Holder::fn_00527a2c(int param_1)
{
    this->fn_005279d0(param_1, m10);
    return param_1;
}

// HYPOTHESIS: the class is unknown; the symbol table says tSphere, which is declared only in
// unsorted/tSphere.cpp; only the pointer at +0x28 is used.
class fn_00527afe_Holder
{
public:
    char pad[0x28];
    void* m28;
    void* fn_00527afe();
};

// FUNCTION: STARFLEETOP 0x00527afe
void* fn_00527afe_Holder::fn_00527afe()
{
    return m28;
}

// HYPOTHESIS: the class is unknown; only the short at +0x30 is used.
class fn_00527b02_Holder
{
public:
    char pad[0x30];
    short m30;
    short fn_00527b02();
};

// FUNCTION: STARFLEETOP 0x00527b02
short fn_00527b02_Holder::fn_00527b02()
{
    return m30;
}

// HYPOTHESIS: the class is unknown; only three dwords at +0x10 are used.
class fn_00527b07_Holder
{
public:
    char pad[0x10];
    long m10;
    long m14;
    long m18;
    void fn_00527b07(long a, long b, long c);
};

// FUNCTION: STARFLEETOP 0x00527b07
void fn_00527b07_Holder::fn_00527b07(long a, long b, long c)
{
    m10 = a;
    m14 = b;
    m18 = c;
}

// FUNCTION: STARFLEETOP 0x00527c51
float* fn_00527a2c_Holder::fn_00527c51(float* param_1)
{
    int count = m34;
    if (count > 0) {
        // HYPOTHESIS: the last 0x58-byte element of an array following the header
        fn_00527a2c_Holder* last = (fn_00527a2c_Holder*)((char*)this + count * 0x58 - 0x20);
        last->fn_00527a2c((int)param_1);
        return param_1;
    }
    param_1[0] = 0.0f;
    param_1[1] = 0.0f;
    param_1[2] = 0.0f;
    return param_1;
}

// HYPOTHESIS: the class is unknown; only the double at +0x20 and the virtual in slot 1 are used.
class fn_00527c83_Holder
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    char pad[0x18];
    double m20;
    void fn_00527c83();
};

// FUNCTION: STARFLEETOP 0x00527c83
void fn_00527c83_Holder::fn_00527c83()
{
    m20 = -1.0;
    vfunction2();
}
