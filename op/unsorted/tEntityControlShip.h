//	tEntityControlShip.h: tEntityControlShip, the controller of a ship entity.
// Evidence:  RTTI (base tEntityControl), vftable 0x00797f68; original file unknown.

#ifndef tEntityControlShip_h
#define tEntityControlShip_h 1

#include "unsorted/tEntityControl.h"

class tEntityControlShip;

// HYPOTHESIS: an entry handed out by tObject_004230b9 (STARFLEETOP
// 0x0042310b), seen only through the fields 0x00421b42 and 0x00421bbe fill in.
class tObject_0042310b_entry {
public:
    int m_00;
    float m_04;
    // HYPOTHESIS: a point; 0x00421c5b copies it whole from a by-value
    // argument, 0x00421bbe one component at a time.
    tPoint3 m_08;
    short m_14;
    char pad_16[0x02];
    int m_18;
    int m_1c;
    char m_20;
    char pad_21[0x07];
    double m_28;
    double m_30;
};

// HYPOTHESIS: a 12-byte member object with a constructor at
// STARFLEETOP 0x004230b9 and a destructor; its class is not yet known.
class tObject_004230b9 {
public:
    tObject_004230b9();
    ~tObject_004230b9();
    tObject_0042310b_entry *fn_0042310b(tEntityControlShip *owner);
    void fn_00423142();
    void fn_00423165(tObject_0042310b_entry *entry);
    void fn_00423232(tObject_0042310b_entry *entry);
    // HYPOTHESIS: the first entry of the list; 0x00421bbe reads its m_00.
    tObject_0042310b_entry *m_00;
    int m_04;
    int m_08;
};

// Claimed in unsorted/fn_00423000.cpp.
int* __fastcall fn_004230b9(int* p);

// MATCH-ONLY: 0x004230b9 is most likely this constructor itself; it is claimed as a free
// function, so the constructor forwards to it under the claimed name.
inline tObject_004230b9::tObject_004230b9()
{
    fn_004230b9((int *)this);
}

// HYPOTHESIS: what slot 27 of the ship's object at 0xad4 returns; 0x00421ea9
// reads only the float at 0x18 and compares it with 10.
class tObject_00421ea9_part {
public:
    char pad_00[0x18];
    float m_18;
};

// HYPOTHESIS: the object held at 0xad4 of the ship; only slot 27 (offset
// 0x6c) is called, without arguments, returning a pointer.
class tObject_00421ea9_member {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual void vfunction17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual tObject_00421ea9_part *vfunction27();
};

// HYPOTHESIS: the controlled ship, seen only through the three shorts
// this constructor copies.
class tObject_00421939_ship {
public:
    // HYPOTHESIS: five arguments, as 0x00421d83 pushes them; their types and
    // the return type are not yet known.
    void fn_004102fe(int param_1, int param_2, int param_3, int param_4, int param_5);
    // HYPOTHESIS: five arguments, as 0x00421ea9 pushes them.
    void fn_004102d9(int param_1, int param_2, int param_3, int param_4, int param_5);
    // HYPOTHESIS: called by 0x004222e8 with the ship still in ecx, its
    // result tested as a bool.
    bool fn_00419c87();
    // HYPOTHESIS: the entity's virtuals; only slot 54 (offset 0xd8) is called,
    // by 0x0042222a, without arguments, returning a float.
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual void vfunction17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual void vfunction31();
    virtual void vfunction32();
    virtual void vfunction33();
    virtual void vfunction34();
    virtual void vfunction35();
    virtual void vfunction36();
    virtual void vfunction37();
    virtual void vfunction38();
    virtual void vfunction39();
    virtual void vfunction40();
    virtual void vfunction41();
    virtual void vfunction42();
    virtual void vfunction43();
    virtual void vfunction44();
    virtual void vfunction45();
    virtual void vfunction46();
    virtual void vfunction47();
    virtual void vfunction48();
    virtual void vfunction49();
    virtual void vfunction50();
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53();
    virtual float vfunction54();
    char pad_04[0x18];
    // HYPOTHESIS: the entity's fID; 0x00421ea9 compares it with an entity ID.
    int fID;
    char pad_20[0x14];
    // HYPOTHESIS: the ship is the controlled tEntity; these are its
    // fCurrPos and fLastPos.
    tPoint3 fCurrPos;
    tPoint3 fLastPos;
    char pad_4c[0x44];
    short m_90;
    short m_92;
    short m_94;
    char pad_96[0x7de];
    int m_874;
    char pad_878[0x2c];
    // HYPOTHESIS: a turn rate that 0x004222e8 reads, and the turn it sets.
    float m_8a4;
    float m_8a8;
    // HYPOTHESIS: two rates that 0x0042258d sets.
    float m_8ac;
    float m_8b0;
    char pad_8b4[0x10];
    // HYPOTHESIS: a float scale that 0x0042222a multiplies into its result.
    float m_8c4;
    char pad_8c8[0x04];
    tPoint3 m_8cc;
    tPoint3 m_8d8;
    char pad_8e4[0x15c];
    int m_a40;
    char pad_a44[0x90];
    tObject_00421ea9_member *m_ad4;
};

// 0x68 bytes (the RTTI class estimate). The controlled entity is tEntityControl's member at
// +4; the functions read it as the ship stand-in above.
class tEntityControlShip : public tEntityControl {
public:
    tEntityControlShip(tEntity *entity);
    virtual ~tEntityControlShip();
    // Slot 1 of the vtable at 0x00797f68.
    virtual void fn_00422711();
    // Slots 2 to 5, pure in tEntityControl: bodies the linker folded with other classes'.
    virtual void fn_004088d6();
    virtual void fn_00436663();
    virtual int fn_0043666d();
    virtual void fn_00407d08();
    // Virtuals in the order of the vtable at 0x00797f68, from slot 6.
    virtual void fn_00421db6();
    virtual void fn_0042258d();
    virtual void fn_00422a36();
    virtual void fn_00422cbe();
    virtual void fn_00422187(tPoint3 &point);
    virtual void fn_00421e76(tObject_0042310b_entry *entry);
    virtual void fn_00421ea9(tObject_0042310b_entry *entry);
    virtual void fn_004220d5(tObject_0042310b_entry *entry);
    virtual float fn_0042222a(float param_1, float *param_2);
    virtual void fn_004221f5(tObject_0042310b_entry *entry);
    virtual void fn_004222e8(short param_1, int param_2);
    virtual void fn_00421b42(short param_1, int param_2);
    virtual void fn_00421bbe(tPoint3 param_1);
    virtual void fn_00421c5b(tPoint3 param_1);
    virtual void fn_00421d0d(int param_1);
    virtual void fn_00421c99(int param_1);
    // HYPOTHESIS: slot 27 (vfunction27) of the vtable; slots 22 to 25 are not declared yet
    // (0x00422ff8, 0x0042305e and 0x004230ab are among them).
    // HYPOTHESIS: three consecutive slots before 0x004177c8; 0x004230ab is vfunction25.
    virtual short fn_00422ff8();
    // HYPOTHESIS: returns the current entry's point, and whether there is one.
    virtual void fn_0042305e(tPoint3 &point, bool &valid);
    virtual int fn_004230ab();
    virtual void fn_004177c8(int param_1, int param_2, int param_3, int param_4);
    void fn_00421d83(int param_1);
    // HYPOTHESIS: returns the turn towards the entry's heading or point, in
    // 0x2000 units; it sets only ax, so the result is a short.
    short fn_00422157(tObject_0042310b_entry *entry);
    // HYPOTHESIS: the turn towards a point; 0x00422157 passes the entry's m_08.
    short fn_004221a3(tPoint3 &point);
    int fn_00423025(tObject_0042310b_entry *entry);
    void fn_00422214();
    // HYPOTHESIS: whether the entry is done; it reads the controlled entity at +4 and calls
    // 0x00422157 with this.
    iTruth fn_00422939(tObject_0042310b_entry *entry);
    // HYPOTHESIS: members called with this by 0x00422711; signatures unknown.
    void fn_00422737();
    void fn_00422edb();
    // HYPOTHESIS: queues a kWarpOut message for the ship; may be one of the undeclared slots.
    void fn_00422cd3();
    // HYPOTHESIS: 0x00422a36 passes the map object's subtype for asteroids and dust, and 5
    // in an ion storm.
    void fn_00422d13(int param_1);
    void fn_00422e11(int param_1);

    int m_08;
    int m_0c;
    double m_10;
    // HYPOTHESIS: four points copied from the ship by 0x00421db6.
    tPoint3 m_18;
    tPoint3 m_24;
    tPoint3 m_30;
    tPoint3 m_3c;
    short m_48;
    short m_4a;
    short m_4c;
    short m_4e;
    tObject_004230b9 m_50;
    char m_5c;
    char m_5d;
    short m_5e;
    double m_60;
};

typedef char tEntityControlShip_size_is_0x68[ sizeof( tEntityControlShip ) == 0x68 ? 1 : -1 ];

#endif	// tEntityControlShip_h
