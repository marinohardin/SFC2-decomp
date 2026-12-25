//	tModel0.h: tModel0, a 3D model made of vertices and polygons.
// Evidence:  class (RTTI: base t3DModel, vftable 0x007983e8; original file unknown)

#ifndef tModel0_h
#define tModel0_h 1

#include "unsorted/t3DModel.h"

// The same definition is in unsorted/t3DModel.cpp, where the addresses are claimed.
inline t3DModel::~t3DModel()
{
}

// HYPOTHESIS: the class of the member at +0x2c has no RTTI and no recovered name. The index
// 0x0042ef28 builds: where each run of polygons with one vertex record +0x02 value ends, and the
// middle of each run's vertices.
class fn_0042f100_Member
{
public:
    // body at 0x0042f0f0: clears the four members.
    fn_0042f100_Member();
    // body at 0x0042f100: frees field_04 and field_0c.
    ~fn_0042f100_Member();

    bool field_00;
    unsigned int* field_04;
    unsigned int field_08;
    tPoint3* field_0c;
};

// HYPOTHESIS: a 0x1c-byte record with no vtable, RTTI or recovered name; the member types
// beyond their widths are not shown, and 0x0042ee2c may be its copy constructor instead.
// A polygon points at an array of them, one for each corner; field_00 is the vertex's index.
class fn_0042ee2c_Object
{
public:
    fn_0042ee2c_Object();
    fn_0042ee2c_Object& operator=(const fn_0042ee2c_Object& other);

    unsigned short field_00;	// zero-extended where 0x0042e6d0 uses it as an index
    unsigned short field_02;	// zero-extended where 0x0042ef28 compares it
    int field_04;
    int field_08;
    int field_0c;
    float field_10;	// the texture coordinates, as 0x0042eb52 computes them
    float field_14;
    float field_18;	// 0x004ef881 stores 0.0f
};

// The array allocation in 0x0042eb52 keeps the counter of an empty constructor's loop.
inline fn_0042ee2c_Object::fn_0042ee2c_Object()
{
}

// HYPOTHESIS: the polygon that field_14 and field_18 point at (see tModel0 below); the exe gives no
// name for the type.
struct fn_0042eb52_Polygon
{
    int field_00;	// the number of corners
    int field_04;	// the texture's index
    tPoint3 field_08;	// the normal
    int field_14;
    fn_0042ee2c_Object* field_18;	// the corners
};

// The vftable (16 slots) fills t3DModel's and adds slot 15.
class tModel0 : public t3DModel
{
public:
    // body at 0x0042def5: loads the damage textures once, then clears field_04 to field_28.
    tModel0();
    // body at 0x0042e185; scalar deleting destructor 0x0042e169.
    virtual ~tModel0();
    // slots 1 to 5 (0x0042e26b, 0x0042e4b2, 0x0042e6d0, 0x0042e9d6, 0x0042e650).
    // HYPOTHESIS: the argument types; each count is what the body's ret gives.
    virtual bool vfunction2(unsigned long end, tStream_BasicFile* stream, tEntry_0042f918* entries, char* strings);
    virtual void vfunction3(tView3D* param_1, tEntry_0042f918* param_2, float param_3, int param_4);
    virtual void vfunction4(tView3D* param_1, tEntry_0042f918* param_2, float param_3, float param_4, int param_5);
    virtual void vfunction5(tView3D* param_1, tEntry_0042f918* param_2, unsigned int param_3, int param_4);
    virtual void vfunction6(float param_1);
    // slots 6 to 11 (0x0042ee67, 0x0042ee7a, 0x0042e141, 0x0042e150, 0x0042eecf, 0x0042e155).
    virtual unsigned int fn_0042ee67();
    virtual bool vfunction8(tPoint3* param_1, unsigned int param_2);
    virtual void fn_0042e141(unsigned int param_1);
    virtual void fn_0042e150();
    virtual bool vfunction11(unsigned int param_1, void** param_2, int* param_3, tPoint3** param_4);
    virtual bool fn_0042e155(unsigned int param_1);
    // slot 12 (0x00407d08, shared with other classes): returns field_04, which slot 11 sets.
    virtual unsigned int vfunction13();
    // slots 13 and 14.
    virtual float fn_0042e161();
    virtual float fn_0042e165();
    // slot 15 (0x0042eb52): makes the polygons of field_18 from those of field_14.
    virtual void vfunction16();

    unsigned int field_04;
    unsigned int field_08;	// the number of vertices
    tPoint3* field_0c;	// the vertices
    unsigned int field_10;	// the number of polygons
    // HYPOTHESIS: two arrays of field_10 pointers to 0x1c-byte polygons: the number of corners,
    // a texture's index, a normal (three floats), a word and a pointer to the corners
    // (fn_0042ee2c_Object). The second is the copy slot 15 makes.
    void** field_14;
    void** field_18;
    unsigned int field_1c;
    tPoint3* field_20;	// the vertices as loaded, once slot 5 has transformed them
    float field_24;
    float field_28;
    fn_0042f100_Member field_2c;

    // HYPOTHESIS: a member function, as the destructor calls it with this still in ecx.
    void fn_0042e1c7();
    // HYPOTHESIS: a member function, as 0x0042ee67 calls it with this still in ecx.
    void fn_0042ef28();
};

// field_2c is 0x10 bytes, as its constructor shows; the allocation is 0x3c bytes.
typedef char tModel0_size_is_0x3c[sizeof(tModel0) == 0x3c ? 1 : -1];

#endif	// tModel0_h
