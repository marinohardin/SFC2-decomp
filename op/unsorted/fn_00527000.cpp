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
    void fn_005279d0(int a, float b);
    int fn_00527a2c(int param_1);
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
