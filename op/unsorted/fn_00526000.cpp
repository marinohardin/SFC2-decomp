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
