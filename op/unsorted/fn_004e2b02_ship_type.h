//	fn_004e2b02_ship_type.h: the ship that owns a ship system, as the phaser banks read it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004e2b02_ship_type_h
#define fn_004e2b02_ship_type_h 1

// HYPOTHESIS: the object slot 86 of the object below returns; tShuttleBaySystem's 0x0044ea7e
// reads a count from its slot 9.
class fn_004e2b02_ad4_slot86_result
{
public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual int vfunction10();
    // HYPOTHESIS: an int; 0x00439afa keeps it.
    virtual int vfunction11();
};

// HYPOTHESIS: the object at offset 0xad4 of the ship 0x004e2b02 reads; slot 43 (offset 0xac)
// and slot 160 (offset 0x280) are two tests on it. Its class is not known.
class fn_004e2b02_field_ad4_type
{
public:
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
    virtual bool vfunction44();
    virtual void vfunction45();
    virtual void vfunction46();
    virtual void vfunction47();
    virtual void vfunction48();
    virtual void vfunction49();
    virtual void vfunction50();
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53();
    virtual void vfunction54();
    virtual void vfunction55();
    virtual void vfunction56();
    virtual void vfunction57();
    virtual void vfunction58();
    virtual void vfunction59();
    virtual void vfunction60();
    virtual void vfunction61();
    virtual void vfunction62();
    virtual void vfunction63();
    virtual void vfunction64();
    virtual void vfunction65();
    virtual void vfunction66();
    virtual void vfunction67();
    virtual void vfunction68();
    virtual void vfunction69();
    virtual void vfunction70();
    virtual void vfunction71();
    virtual void vfunction72();
    virtual void vfunction73();
    virtual void vfunction74();
    virtual void vfunction75();
    virtual void vfunction76();
    virtual void vfunction77();
    virtual void vfunction78();
    virtual void vfunction79();
    virtual void vfunction80();
    virtual void vfunction81();
    virtual void vfunction82();
    virtual void vfunction83();
    virtual void vfunction84();
    virtual void vfunction85();
    virtual void vfunction86();
    // HYPOTHESIS: slot 86 may return null (0x0044ea7e tests it once).
    virtual fn_004e2b02_ad4_slot86_result* vfunction87();
    virtual void vfunction88();
    virtual void vfunction89();
    virtual void vfunction90();
    virtual void vfunction91();
    virtual void vfunction92();
    virtual void vfunction93();
    virtual void vfunction94();
    virtual void vfunction95();
    virtual void vfunction96();
    virtual void vfunction97();
    virtual void vfunction98();
    virtual void vfunction99();
    virtual void vfunction100();
    virtual void vfunction101();
    virtual void vfunction102();
    virtual void vfunction103();
    virtual void vfunction104();
    virtual void vfunction105();
    virtual void vfunction106();
    virtual void vfunction107();
    virtual void vfunction108();
    virtual void vfunction109();
    virtual void vfunction110();
    virtual void vfunction111();
    virtual void vfunction112();
    virtual void vfunction113();
    virtual void vfunction114();
    virtual void vfunction115();
    virtual void vfunction116();
    virtual void vfunction117();
    virtual void vfunction118();
    virtual void vfunction119();
    virtual void vfunction120();
    virtual void vfunction121();
    virtual void vfunction122();
    virtual void vfunction123();
    virtual void vfunction124();
    virtual void vfunction125();
    virtual void vfunction126();
    virtual void vfunction127();
    virtual void vfunction128();
    virtual void vfunction129();
    virtual void vfunction130();
    virtual void vfunction131();
    virtual void vfunction132();
    virtual void vfunction133();
    virtual void vfunction134();
    virtual void vfunction135();
    virtual void vfunction136();
    virtual void vfunction137();
    virtual void vfunction138();
    virtual void vfunction139();
    virtual void vfunction140();
    virtual void vfunction141();
    virtual void vfunction142();
    virtual void vfunction143();
    virtual void vfunction144();
    virtual void vfunction145();
    virtual void vfunction146();
    virtual void vfunction147();
    virtual void vfunction148();
    virtual void vfunction149();
    virtual void vfunction150();
    virtual void vfunction151();
    virtual void vfunction152();
    virtual void vfunction153();
    virtual void vfunction154();
    virtual void vfunction155();
    virtual void vfunction156();
    virtual void vfunction157();
    virtual void vfunction158();
    virtual void vfunction159();
    virtual void vfunction160();
    virtual bool vfunction161();
    virtual void vfunction162();
    virtual void vfunction163();
    virtual void vfunction164();
    // HYPOTHESIS: slots 164 and 165 read and set an owner id; 0x0044ea7e sets it to the
    // shuttle bay owner's id when they differ.
    virtual int vfunction165();
    virtual void vfunction166(int param_1);
};

// HYPOTHESIS: the ship that slot 32 of a ship system returns, as 0x004e2b02 reads it: slot 31
// (offset 0x7c) and slot 58 (offset 0xe8) are a test and an id, 0x60 an id handed to
// 0x0042753a, 0x180 a flag and 0xad4 the object above. Its class is not known.
class fn_004e2b02_ship_type
{
public:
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
    // HYPOTHESIS: slot 23 returns a float that 0x0044ea7e compares with a constant.
    virtual float vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual void vfunction31();
    virtual bool vfunction32();
    virtual void vfunction33();
    virtual void vfunction34();
    virtual void vfunction35();
    virtual void vfunction36();
    virtual void vfunction37();
    virtual void vfunction38();
    virtual void vfunction39();
    virtual void vfunction40();
    virtual void vfunction41();
    virtual char* vfunction42();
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
    virtual void vfunction54();
    virtual void vfunction55();
    virtual void vfunction56();
    virtual void vfunction57();
    virtual void vfunction58();
    virtual int vfunction59();
    virtual void vfunction60();
    virtual void vfunction61();
    virtual void vfunction62();
    virtual void vfunction63();
    virtual void vfunction64();
    virtual void vfunction65();
    virtual void vfunction66();
    virtual void vfunction67();
    virtual void vfunction68();
    // HYPOTHESIS: slot 68 (offset 0x110) takes one integer; tShuttleBaySystem's destructor
    // (0x0044e844) passes 0 to the ship of every ID it holds.
    virtual void vfunction69(int param_1);

    char pad04[0x1c - 0x04];
    // HYPOTHESIS: the ship's own id; tPhaserXBank's 0x004e5958 passes it with the target's id
    // to 0x004246ab.
    int field_1c;
    char pad20[0x60 - 0x20];
    int field_60;
    char pad64[0x180 - 0x64];
    int field_180;
    char pad184[0x870 - 0x184];
    int field_870;
    char pad874[0x87d - 0x874];
    // HYPOTHESIS: a string held inline; only its address is taken.
    char field_87d[1];
    char pad87e[0xad4 - 0x87e];
    fn_004e2b02_field_ad4_type* field_ad4;
};

#endif // fn_004e2b02_ship_type_h
