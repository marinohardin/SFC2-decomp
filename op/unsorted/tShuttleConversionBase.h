//	tShuttleConversionBase.h: tShuttleConversionBase, the conversion of a shuttle into another
//	kind, and the five conversions derived from it.
// Evidence:  RTTI for all six classes; vtables 0x007a11e0 (the base), 0x007a1208 (Admin),
//            0x007a1230 (Suicide), 0x007a1258 (ScatterPack), 0x007a1280 (SensorDecoy),
//            0x007a12a8 (Assault); the factory 0x004aa2ac allocates 0x18 bytes for each and
//            stores the kind (0 Admin, 1 Suicide, 2 ScatterPack, 3 SensorDecoy, 4 Assault) at +4
//            after the base constructor (original file unknown)

#ifndef tShuttleConversionBase_h
#define tShuttleConversionBase_h 1

#include "unsorted/tEntity.h"

// HYPOTHESIS: the types; 0x004a9fd9 passes field_0c and field_08 and tests the result as signed.
int fn_004a9f1d( tID id, long n );
// HYPOTHESIS: the return type; 0x004a9ff2 passes field_0c and field_08 and returns the result.
bool fn_004aa000( tID id, long n );
// Returns true when it raised the count; 0x004aa0d1 ignores the result.
bool fn_004aa0ed( tID id, long n );
bool fn_004aa1be( tID id, long kind );
// HYPOTHESIS: a member of the ship system class that slot 0x138 of the object at 0xad4 returns;
// no class is recorded for 0x0043d1b6, so it is declared free, taking the object in ecx.
void __fastcall fn_0043d1b6( tObject_0044715d_system *system );
// HYPOTHESIS: declared like 0x0043d1b6; 0x004aa3f3 passes the same object in ecx and uses no result.
void __fastcall fn_0043d192( tObject_0044715d_system *system );

class tShuttleConversionBase
{
public:
	// HYPOTHESIS: 0x004a9f83 stores pEntity->fID (+0x1c) at +0xc and the second argument at +8.
	// MATCH-ONLY: throw() for the factory 0x004aa2ac, which keeps no unwind state around its new
	// expressions: the original's compiler saw this constructor's body, which throws nothing.
	tShuttleConversionBase( tEntity *pEntity, long n ) throw();
	virtual ~tShuttleConversionBase();					// slot 0
	// Slot 1 is _purecall in the base; the derived classes fill it with folded bodies
	// (0x00504078, 0x0042f305) that Ghidra types as returning a float.
	virtual float vfunction2() = 0;						// slot 1, HYPOTHESIS: the type
	// 0x004a9fd9: true when 0x004a9f1d( field_0c, field_08 ) is positive.
	virtual bool vfunction3();							// slot 2
	// 0x004a9ff2; the derived overrides return its result.
	virtual bool vfunction4();							// slot 3, HYPOTHESIS: the type
	// 0x004aa0d1: once only, guarded by field_14.
	virtual void vfunction5();							// slot 4
	// 0x004aa225: counts field_10 down by the argument and returns the percentage done.
	virtual unsigned short vfunction6( float fElapsed );	// slot 5
	virtual char vfunction7();							// slot 6, 0x0050b9a2: field_14
	virtual long vfunction8();							// slot 7, 0x00407d08 (folded): field_04
	virtual unsigned short vfunction9();				// slot 8, 0x004a9fb1: field_16

	long field_04;				// the kind, written by the derived constructors
	long field_08;				// the constructor's second argument
	tID field_0c;				// the entity's ID, passed to tEntityMgr::fn_0042496f
	float field_10;				// time left; the constructor sets 2.0
	char field_14;				// set once vfunction5 has run
	unsigned short field_16;	// percentage done, capped at 98 while running
};
typedef char tShuttleConversionBase_size_is_0x18[ sizeof( tShuttleConversionBase ) == 0x18 ? 1 : -1 ];
// The factory; 0x0048e05c passes the player's ship, 0 and a kind from 1 to 4.
tShuttleConversionBase *fn_004aa2ac( tEntity *pEntity, long nFrom, long nTo );

// HYPOTHESIS: the factory; 0x0051ae87 passes the ship, the kind converted from and the kind to make.
tShuttleConversionBase *fn_004aa2ac( tEntity *pEntity, long n, long kind );

class tShuttleConvertToAdmin : public tShuttleConversionBase
{
public:
	tShuttleConvertToAdmin( tEntity *pEntity, long n ) : tShuttleConversionBase( pEntity, n ) { field_04 = 0; }
	virtual ~tShuttleConvertToAdmin();
	virtual float vfunction2();							// 0x00504078 (folded)
};

class tShuttleConvertToSuicide : public tShuttleConversionBase
{
public:
	tShuttleConvertToSuicide( tEntity *pEntity, long n ) : tShuttleConversionBase( pEntity, n ) { field_04 = 1; }
	virtual ~tShuttleConvertToSuicide();
	virtual float vfunction2();							// 0x00504078 (folded)
	virtual bool vfunction3();							// 0x004aa3b1
	virtual bool vfunction4();							// 0x004aa3f3
	virtual void vfunction5();							// 0x004aa436
};

class tShuttleConvertToScatterPack : public tShuttleConversionBase
{
public:
	tShuttleConvertToScatterPack( tEntity *pEntity, long n ) : tShuttleConversionBase( pEntity, n ) { field_04 = 2; }
	virtual ~tShuttleConvertToScatterPack();
	virtual float vfunction2();							// 0x00504078 (folded)
	virtual bool vfunction3();							// 0x004aa497
	virtual bool vfunction4();							// 0x004aa524
	virtual void vfunction5();							// 0x004aa60f
};

class tShuttleConvertToSensorDecoy : public tShuttleConversionBase
{
public:
	tShuttleConvertToSensorDecoy( tEntity *pEntity, long n ) : tShuttleConversionBase( pEntity, n ) { field_04 = 3; }
	virtual ~tShuttleConvertToSensorDecoy();
	virtual float vfunction2();							// 0x0042f305 (folded)
};

class tShuttleConvertToAssault : public tShuttleConversionBase
{
public:
	tShuttleConvertToAssault( tEntity *pEntity, long n ) : tShuttleConversionBase( pEntity, n ) { field_04 = 4; }
	virtual ~tShuttleConvertToAssault();
	virtual float vfunction2();							// 0x00504078 (folded)
	virtual bool vfunction3();							// 0x004aa6ef
	virtual bool vfunction4();							// 0x004aa734
	virtual void vfunction5();							// 0x004aa78a
};

#endif // tShuttleConversionBase_h
