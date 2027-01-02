// Unit:      unsorted/tShipSystemsExt_00449080.cpp
// Functions: 0x00449080 to 0x00449080, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tArmorSystem.h"
#include "unsorted/tBarracksSystem.h"
#include "unsorted/tBatterySystem.h"
#include "unsorted/tBridgeGroupSystem.h"
#include "unsorted/tCargoSystem.h"
#include "unsorted/tCloakSystem.h"
#include "unsorted/tDamageControlGroupSystem.h"
#include "unsorted/tEngineGroupSystem.h"
#define tTractorSystem_ALLOCATED_SIZE 1	// MATCH-ONLY: tTractorSystem with the size allocated here
#include "unsorted/tEntityShip.h"
#include "unsorted/tExcessDamageSystem.h"
#include "unsorted/tHullGroupSystem.h"
#include "unsorted/tLabSystem.h"
#include "unsorted/tOfficerGroupSystem.h"
#include "unsorted/tProbeSystem.h"
#include "unsorted/tSecuritySystem.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tTransporterSystem.h"

// Makes the system of kind param_1 from param_4 records at param_3 and keeps it as number
// param_2.
// FUNCTION: STARFLEETOP 0x00449080
tIndividualShipSystem* tShipSystemsExt::vfunction55( int param_1, int param_2, int* param_3, int param_4 )
{
    static tObject_0040ce21 marker( "New Live." );
    tIndividualShipSystem* system = 0;
    switch( param_1 )
    {
    case 0x40:
        system = new tShuttleBaySystem( (int)this, 0, (fn_004364b6_param3*)param_3, param_4 );
        break;
    case 0x56:
        system = new tTractorSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x42:
        system = new tHullGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x5d:
        system = new tDamageControlGroupSystem( (int)this, 0, param_3, param_4 );
        break;
    case 0x55:
        system = new tTransporterSystem( (int)this, 0, (fn_004364b6_param3*)param_3, param_4 );
        break;
    case 0x60:
        system = new tExcessDamageSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x62:
        {
            static tObject_0040ce21 officer( "Officer on Deck!" );
            system = new tOfficerGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        }
        break;
    case 0x3e:
        {
            static tObject_0040ce21 probe( "Probe this!" );
            system = new tProbeSystem( (int)this, 0, (fn_004364b6_param3*)param_3, param_4 );
        }
        break;
    case 0x46:
        system = new tCargoSystem( (int)this, 0, param_3, param_4 );
        break;
    case 0x4e:
        system = new tBatterySystem( (int)this, 0, (fn_004364b6_param3*)param_3, param_4 );
        break;
    case 0x54:
        system = new tLabSystem( (int)this, 0, param_3, param_4 );
        break;
    case 0x3d:
        system = new tCloakSystem( (int)this, 0, (int)param_3, param_4 );
        break;
    case 0x53:
        system = new tSecuritySystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x47:
        system = new tBarracksSystem( (int)this, 0, param_3, param_4 );
        break;
    case 0x41:
        system = new tArmorSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x4f:
        system = new tBridgeGroupSystem( (int)this, 0, param_3, param_4 );
        break;
    case 0x36:
        system = new tShieldGroup( (int)this, 0, (int)param_3, param_4 );
        break;
    case 0x48:
        system = new tEngineGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    case 0x59:
        system = new tSensorGroupSystem( (fn_owner_type*)this, 0, param_3, param_4 );
        break;
    default:
        return 0;
    }
    if( !system )
        return 0;
    ((tIndividualShipSystem**)m584)[ param_2 ] = system;
    (&m04)->vfunction22( system );
    vfunction39();
    return system;
}

// The exit destructor of `probe`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00449877 _$E18

// The exit destructor of `officer`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00449878 _$E17

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00449879 _$E16
