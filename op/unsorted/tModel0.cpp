// Unit:      unsorted/tModel0.cpp
// Evidence:  class name from RTTI; original file unknown
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: tModel0 derives from t3DModel, whose destructor is inline: the destructor at
// 0x0042e185 ends by storing the t3DModel vtable. t3DModel is declared only in t3DModel.cpp, so
// no base is declared here and that destructor stays partial until the class has a header.
// Only the members and virtuals this unit's functions need are declared; the virtuals' slots
// (9, 10, 12 and 14 in the exe) are not reproduced.
// HYPOTHESIS: the class of the member at +0x2c has no RTTI and no recovered name; only its
// destructor (0x0042f100) and the members read here are declared, and its size is not known.
class fn_0042f100_Member
{
public:
    ~fn_0042f100_Member();

    bool field_00;
    char field_01[7];
    unsigned int field_08;
};

class tModel0
{
public:
    virtual ~tModel0();
    virtual void fn_0042e141(unsigned int param_1);
    virtual void fn_0042e150();
    virtual bool fn_0042e155(unsigned int param_1);
    virtual float fn_0042e161();
    virtual float fn_0042e165();
    virtual unsigned int fn_0042ee67();

    unsigned int field_04;
    char field_08[0x14];
    unsigned int field_1c;
    char field_20[4];
    float field_24;
    float field_28;
    fn_0042f100_Member field_2c;

    // HYPOTHESIS: a member function, as the destructor calls it with this still in ecx.
    void fn_0042e1c7();
    // HYPOTHESIS: a member function, as 0x0042ee67 calls it with this still in ecx.
    void fn_0042ef28();
};

// FUNCTION: STARFLEETOP 0x0042e141
void tModel0::fn_0042e141(unsigned int param_1)
{
    field_1c = param_1 | 0x80000000;
}

// FUNCTION: STARFLEETOP 0x0042e150
void tModel0::fn_0042e150()
{
    field_1c = 0;
}

// FUNCTION: STARFLEETOP 0x0042e155
bool tModel0::fn_0042e155(unsigned int param_1)
{
    field_04 = param_1;
    return true;
}

// FUNCTION: STARFLEETOP 0x0042e161
float tModel0::fn_0042e161()
{
    return field_24;
}

// FUNCTION: STARFLEETOP 0x0042e165
float tModel0::fn_0042e165()
{
    return field_28;
}

// FUNCTION: STARFLEETOP 0x0042e169
// FUNCTION: STARFLEETOP 0x0042e185
tModel0::~tModel0()
{
    fn_0042e1c7();
}

// HYPOTHESIS: a 0x1c-byte record with no vtable, RTTI or recovered name; the member types
// beyond their widths are not shown, and 0x0042ee2c may be its copy constructor instead.
class fn_0042ee2c_Object
{
public:
    fn_0042ee2c_Object& operator=(const fn_0042ee2c_Object& other);

    short field_00;
    short field_02;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

// FUNCTION: STARFLEETOP 0x0042ee2c
fn_0042ee2c_Object& fn_0042ee2c_Object::operator=(const fn_0042ee2c_Object& other)
{
    field_00 = other.field_00;
    field_02 = other.field_02;
    field_04 = other.field_04;
    field_08 = other.field_08;
    field_0c = other.field_0c;
    field_10 = other.field_10;
    field_14 = other.field_14;
    field_18 = other.field_18;
    return *this;
}

// FUNCTION: STARFLEETOP 0x0042ee67
unsigned int tModel0::fn_0042ee67()
{
    if (!field_2c.field_00)
        fn_0042ef28();
    return field_2c.field_08;
}
