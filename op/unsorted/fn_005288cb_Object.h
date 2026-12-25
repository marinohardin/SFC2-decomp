//	fn_005288cb_Object.h: the unnamed class destroyed by 0x005288cb and the types of its members.
// Evidence:  calls (original names and file unknown)

#ifndef fn_005288cb_Object_h
#define fn_005288cb_Object_h 1

void* __fastcall fn_005288a4(void* p);
void __fastcall fn_005289c4(void* p);
void __fastcall fn_005289fc(void* p);

// HYPOTHESIS: the type of the pointees that 0x00528532 is called on; its one dword argument is of
// unknown type.
class fn_00528532_Object
{
public:
    void fn_00528532(long a);
};

// HYPOTHESIS: the type of the hundred objects at +0x14, destroyed by 0x005289c4; the symbol table
// gives that callee as a __fastcall function here, so the inline destructor forwards to it.
class fn_005288cb_Element
{
public:
    ~fn_005288cb_Element() { fn_005289c4(this); }
    fn_00528532_Object* field_0[5];
    long field_14;
    long field_18;
    short field_1c;
    float field_20;
};

// HYPOTHESIS: the type of the member at +0x1a4, destroyed by 0x005289fc; its 0x10 bytes are what
// the 0x1b4 allocated by 0x00528e62 leaves for it. 0x00528b17 reads a point at +0 (kept as three
// floats, without a constructor) and a path at +0xc.
class fn_005288cb_Member
{
public:
    ~fn_005288cb_Member() { fn_005289fc(this); }
    float field_0[3];
    class tRealitiveFlightPath* field_c;
};

// HYPOTHESIS: this is the destructor of the unnamed class constructed by 0x005288a4; the five
// objects at +0 have no destructor of their own and their type is unknown.
class fn_005288cb_Object
{
public:
    // MATCH-ONLY: 0x005288a4, which reads as this constructor, is claimed as a __fastcall function.
    fn_005288cb_Object() { fn_005288a4(this); }
    ~fn_005288cb_Object();
    void fn_0052893f(long a);
    fn_00528532_Object* field_0[5];
    fn_005288cb_Element* field_14[100];
    fn_005288cb_Member field_1a4;
};

#endif // fn_005288cb_Object_h
