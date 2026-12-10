// HYPOTHESIS: class unknown; layout taken from the stores
class fn_00526128_Type {
public:
    float m0;
    short m4;
    long m8;
    fn_00526128_Type* fn_00526128();
};

// FUNCTION: STARFLEETOP 0x00526128
fn_00526128_Type* fn_00526128_Type::fn_00526128()
{
    m4 = 0;
    m8 = 0;
    m0 = 0.0f;
    return this;
}

// HYPOTHESIS: class unknown; layout taken from the loads
class fn_0052635d_Type {
public:
    char pad0[0x34];
    long m34;
    char pad38[0x89c - 0x38];
    short m89c[1][8];
    char fn_00527b1f(float a, long b, long c);
    bool fn_0052635d(float a);
};

// FUNCTION: STARFLEETOP 0x0052635d
bool fn_0052635d_Type::fn_0052635d(float a)
{
    char first = fn_00527b1f(a, 0, 0);
    if (first != -1) {
        for (long i = first; i < m34; i++) {
            if (m89c[i][0] == 0) {
                return true;
            }
        }
    }
    return false;
}

// HYPOTHESIS: class unknown; layout taken from the loads
class fn_0052645c_Type {
public:
    char pad[0xa18];
    float ma18;
    float ma1c;
    float fn_0052645c(float x);
    float fn_0052648f(float x);
};

// FUNCTION: STARFLEETOP 0x0052645c
float fn_0052645c_Type::fn_0052645c(float x)
{
    if (x == 0.0f) {
        return ma1c;
    }
    return fn_0052648f(x) - ma18;
}
