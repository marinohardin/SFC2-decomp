//	tShipSystemsFighter.h: tShipSystemsFighter, a fighter's ship systems (RTTI, vftable 0x0079cc78).
// Evidence:  class (RTTI; constructor 0x00444046; original file unknown)

#ifndef tShipSystemsFighter_h
#define tShipSystemsFighter_h 1

#include "unsorted/tShipSystems.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tIndividualShipSystemList.h"
#include <string>

// HYPOTHESIS: the slots before the destructor are not recovered; 0x00444004 calls the
// deleting destructor through slot 169 (+0x2a4), so it is declared after 168 others.
class tShipSystemsFighter : public tShipSystems
{
public:
    virtual int vfunction1();
    virtual float vfunction2();
    virtual float vfunction3();
    virtual int vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual int vfunction11( int param_1, int param_2, int param_3 );
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15( tNetMsg_kUpdateInternals* msg );
    virtual void vfunction16();
    virtual bool vfunction17();
    virtual void vfunction18( bool param_1 );
    // HYPOTHESIS: two arguments, 0x00444dfa ends with ret 8.
    virtual void vfunction19( int param_1, char param_2 );
    virtual void vfunction20( int param_1 );
    virtual bool vfunction21( bool param_1 );
    virtual float vfunction22( float param_1 );
    virtual float vfunction23( float param_1 );
    virtual void vfunction24( tObject_004498e2_msg* msg );
    virtual void vfunction25( char* param_1 );
    virtual void vfunction26( float param_1 );
    virtual tMinMaxFloat* vfunction27();
    virtual tMinMaxFloat* vfunction28();
    virtual tMinMaxFloat* vfunction29();
    virtual tMinMaxFloat* vfunction30();
    virtual tMinMaxFloat* vfunction31();
    virtual tMinMaxFloat* vfunction32();
    virtual tMinMaxFloat* vfunction33();
    virtual tMinMaxFloat* vfunction34();
    virtual tMinMaxFloat* vfunction35();
    virtual tMinMaxFloat* vfunction36();
    virtual tMinMaxFloat* vfunction37();
    virtual tMinMaxFloat* vfunction38();
    virtual void vfunction39();
    virtual void vfunction40();
    virtual tMinMaxFloat* vfunction41();
    virtual tValue<float>* vfunction42();
    virtual bool vfunction43();
    virtual bool vfunction44();
    virtual void vfunction45( bool param_1 );
    virtual void vfunction46( int param_1 );
    virtual float vfunction47();
    virtual float vfunction48();
    virtual float vfunction49();
    virtual void vfunction50();
    virtual float vfunction51( int param_1 );
    virtual void vfunction52();
    virtual tShipSystemManager* vfunction53();
    virtual tTacticalStoresManager* vfunction54();
    virtual tIndividualShipSystem* vfunction55( int param_1, int param_2, int* param_3, int param_4 );
    virtual tBaseWeapon* vfunction56( int param_1, int param_2, int param_3, int param_4, int param_5, int param_6 );
    virtual char* vfunction57();
    virtual char* vfunction58();
    virtual int vfunction59();
    virtual int vfunction60();
    virtual int vfunction61();
    virtual int vfunction62();
    virtual int vfunction63();
    virtual int vfunction64();
    virtual int vfunction65();
    virtual int vfunction66();
    virtual int vfunction67();
    virtual int vfunction68();
    virtual int vfunction69();
    virtual int vfunction70();
    virtual int vfunction71();
    virtual int vfunction72();
    virtual int vfunction73();
    virtual int vfunction74();
    virtual int vfunction75();
    virtual int vfunction76();
    virtual int vfunction77();
    virtual int vfunction78();
    virtual int vfunction79();
    virtual int vfunction80();
    virtual int vfunction81();
    virtual int vfunction82();
    virtual int vfunction83();
    virtual int vfunction84();
    virtual int vfunction85();
    virtual int vfunction86();
    virtual int vfunction87();
    virtual int vfunction88();
    virtual int vfunction89();
    virtual int vfunction90();
    virtual int vfunction91();
    virtual int vfunction92();
    virtual int vfunction93();
    virtual int vfunction94();
    virtual int vfunction95();
    virtual int vfunction96();
    virtual int vfunction97();
    virtual int vfunction98();
    virtual int vfunction99();
    virtual int vfunction100();
    virtual int vfunction101();
    virtual int vfunction102();
    virtual int vfunction103();
    virtual int vfunction104();
    virtual int vfunction105();
    virtual int vfunction106();
    virtual void vfunction107( float param_1 );
    virtual int vfunction108();
    virtual float vfunction109( float param_1, int param_2 );
    virtual float vfunction110( int param_1, int param_2 );
    virtual void vfunction111( int param_1 );
    virtual int vfunction112( int param_1, int param_2 );
    virtual float vfunction113();
    virtual void vfunction114( float param_1 );
    virtual void vfunction115( float param_1 );
    virtual void vfunction116( float param_1 );
    virtual void vfunction117( float param_1 );
    virtual float vfunction118();
    virtual void vfunction119();
    virtual float vfunction120();
    virtual float vfunction121();
    virtual float vfunction122();
    virtual tMinMaxFloat* vfunction123();
    virtual float vfunction124();
    virtual float vfunction125();
    virtual tMinMaxFloat* vfunction126();
    virtual void vfunction127( float param_1 );
    virtual void vfunction128( float param_1 );
    virtual void vfunction129( float param_1 );
    virtual void vfunction130( float param_1 );
    virtual tMinMaxFloat* vfunction131();
    virtual float vfunction132();
    virtual void vfunction133();
    virtual float vfunction134();
    virtual float vfunction135();
    virtual float vfunction136();
    virtual tMinMaxFloat* vfunction137();
    virtual float vfunction138();
    virtual int vfunction139();
    virtual int vfunction140();
    virtual void vfunction141( int param_1 );
    virtual int vfunction142();
    virtual char vfunction143();
    virtual void vfunction144( char param_1 );
    virtual bool vfunction145( int param_1, unsigned int param_2, int param_3, int param_4, int param_5 );
    virtual int vfunction146(int, int);
    virtual tIndividualShipSystemList* vfunction147();
    virtual int vfunction148( int param_1 );
    virtual int vfunction149( int param_1 );
    virtual void vfunction150( float param_1 );
    virtual int vfunction151();
    virtual int* vfunction152( int* param_1 );
    virtual void vfunction153();
    virtual void vfunction154( int param_1 );
    virtual int vfunction155();
    virtual int vfunction156();
    virtual int* vfunction157( short );
    virtual void vfunction158( int param_1, char param_2 );
    virtual char vfunction159(int);
    virtual void vfunction160( char param_1 );
    virtual char vfunction161();
    virtual void vfunction162( short param_1 );
    virtual void vfunction163();
    virtual void vfunction164();
    virtual int vfunction165();
    virtual void vfunction166( int param_1 );
    virtual void vfunction167();
    virtual void vfunction168();
    virtual void vfunction169( int param_1 );
    tShipSystemsFighter( int param_1 );
    // HYPOTHESIS: 0x00444926 calls it on this with two floats and uses the float it returns.
    float fn_004447ce( float param_1, float param_2 );
    // Slot 169 (+0x2a4), the 170th: 0x0044524b calls vfunction173 through +0x2b0.
    virtual ~tShipSystemsFighter();
    virtual void vfunction171();
    virtual void vfunction172( int param_1, std::string param_2 );
    virtual void vfunction173( int param_1 );

    // The layout is read from the members the constructor (0x00444046) builds.
    int m04;
    int m08;
    int m0c;
    int m10;
    int m14;
    tMinMaxFloat m18;
    float m3c;
    float m40;
    tIndividualShipSystemList m44;
    char m5c4[0x128];
    int m6ec;
    tMinMaxFloat m6f0;
    tValue<float> m714;
    tMinMaxFloat m730;
    tMinMaxFloat m754;
    tMinMaxFloat m778;
    tMinMaxFloat m79c;
    tMinMaxFloat m7c0;
    tMinMaxFloat m7e4;
    int m808;
    int m80c;
    int m810;
    int m814;
    double m818;
    int m820;
    char m824;
    int m828;
    short m82c;
    double m830;
};

// HYPOTHESIS: the size; the constructor (0x00444046) writes no member past m830.
typedef char tShipSystemsFighter_size_is_0x838[ sizeof( tShipSystemsFighter ) == 0x838 ? 1 : -1 ];

#endif	// tShipSystemsFighter_h
