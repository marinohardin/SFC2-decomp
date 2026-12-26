// unsorted/tVariableBtn.cpp: tVariableBtn.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tSecurityOfficerSystem.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;
extern tUIStage g_0092e4a0;

bool fn_0046a9e2();
char fn_0046a9f3();
void fn_0048f0d6();
void fn_0048f689( fn_004a7639_Object *aObject );

// FUNCTION: STARFLEETOP 0x004d5084
void tVariableBtn::vfunction8( const tRect *area )
{
	if ( !field_17c )
	{
		tObjBase::vfunction8( area );
	}
	else
	{
		tControl::vfunction18();
	}
}

// FUNCTION: STARFLEETOP 0x004d50a0
void tVariableBtn::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
		vfunction15( false );
		break;
	case 2:
		vfunction15( true );
		return;
	case 3:
		break;
	default:
		return;
	}
	tValueIntStat *stat = dynamic_cast<tValueIntStat *>( field_0x4 );
	if ( stat )
	{
		// HYPOTHESIS: the first value is read through a pointer to the stat and the second from
		// a copy of it (the original copies all 0x10 bytes to the stack for the one field).
		tInternalStat *value = &stat->m18;
		vfunction55( value->m00 );
		vfunction21( ( (tInternalStat)*stat ).m08 );
		if ( field_184 == 1 )
		{
			if ( ( stat->m18.m0c > 0.8 && stat->m18.m00 != 0x59 ) || stat->m18.m0c > 0.99 )
			{
				vfunction49( true );
				field_190 = 0xd;
				vfunction54( 0xd );
			}
			else
			{
				vfunction54( stat->m18.m04 );
			}
		}
		else
		{
			vfunction54( stat->m18.m04 );
		}
	}
}

// HYPOTHESIS: 0x004d4687 returns the asset's id; tUIStage.h declares it with another type.
// FUNCTION: STARFLEETOP 0x004d519f
void tVariableBtn::vfunction48( int arg )
{
	if ( arg )
	{
		int id = (int)g_0092e4a0.fn_004d4687( arg );
		tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
		tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
		if ( btn )
		{
			field_48 = id;
			field_17c = false;
			vfunction50();
			vfunction15( false );
			field_140 = btn->field_118;
			field_144.fn_004c99f4( &btn->field_11C );
			field_144.fn_006860f0( this );
			field_144.fn_00685fc0( this );
		}
	}
	else
	{
		field_17c = true;
		tControl::vfunction18();
		vfunction15( true );
	}
}

// FUNCTION: STARFLEETOP 0x004d5254
void tVariableBtn::vfunction51( tIndividualShipSystem *system )
{
	field_180 = system;
	field_188 = dynamic_cast<tBaseWeapon *>( system );
}

// FUNCTION: STARFLEETOP 0x004d5282
void tVariableBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	vfunction42();
	if ( field_180 )
	{
		vfunction53();
	}
}

// FUNCTION: STARFLEETOP 0x004d52b3
void tVariableBtn::vfunction53()
{
	switch ( field_184 )
	{
	case 2:
		{
			tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
			if ( ship )
			{
				tSecurityOfficerSystem *security = ship->field_ad4->vfunction77();
				if ( security && field_180->vfunction13() != 0x18 )
				{
					// HYPOTHESIS: the officer's list holds the systems themselves; its header
					// types them as ints.
					security->fn_0043ca04( (int)field_180 );
				}
			}
		}
		break;
	case 1:
		{
			tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
			tEngineeringOfficerSystem *engineer = ship->field_ad4->vfunction76();
			if ( engineer )
			{
				engineer->fn_0043b86a( field_180 );
			}
		}
		break;
	case 0:
		if ( field_188 )
		{
			// HYPOTHESIS: the byte at +0x136 of the weapon says whether it is selected.
			if ( fn_0046a9e2() || fn_0046a9f3() )
			{
				field_188->pad_136[0] = !field_188->pad_136[0];
				fn_0048f0d6();
				break;
			}
			tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
			ship->field_ad4->vfunction17( false );
			field_188->pad_136[0] = 1;
		}
		fn_0048f689( (fn_004a7639_Object *)field_180 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004d53b7
void tVariableBtn::vfunction54( int n )
{
	if ( n != field_190 || field_194 == 1 )
	{
		if ( field_194 )
		{
			field_194 = 0;
		}
		field_190 = n;
		if ( n <= 6 && field_198 != -1 )
		{
			vfunction49( false );
		}
		else
		{
			vfunction49( true );
		}
		fn_0045f4c2();
	}
}

// FUNCTION: STARFLEETOP 0x004d540d
void tVariableBtn::vfunction55( int n )
{
	if ( field_198 != n )
	{
		field_198 = n;
		if ( n == -1 )
		{
			vfunction49( true );
		}
	}
}
