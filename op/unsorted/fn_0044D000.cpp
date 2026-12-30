#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_00510a85_object.h"
#include "unsorted/fn_0090be9c_type.h"
#include "Tiger/tcrandsequence.h"
#include <stdio.h>

extern char g_0090b4c5;
extern tEntityMgr g_008e1060;

// A member that does not use this: 0x0044b6cc loads its own this into ecx for the call.
// HYPOTHESIS: the parameters' types.
// FUNCTION: STARFLEETOP 0x0044d272
void tShipSystemsExt::fn_0044d272( int param_1, short param_2, int param_3, unsigned short param_4, int param_5 )
{
	if( g_0090b4c5 )
	{
		FILE* file = fopen( "msDamage.txt", "a+" );
		if( file )
		{
			fprintf( file, "----------------------------\n" );
			fprintf( file, "Ship %d Hit:Volly %d, SEED %d: Amount %d: Direction %d\n", param_1, param_5, param_4, param_3, param_2 );
			fprintf( file, "---------------------------\n\n" );
			fclose( file );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0044d2dd
void tShipSystemsExt::vfunction158( int param_1, char param_2 )
{
	if( m9bc[param_1] != param_2 )
	{
		m9bc[param_1] = param_2;
		tIndividualShipSystemList* list = &m04;
		for( tIndividualShipSystem* system = (tIndividualShipSystem*)list->vfunction3(); system; system = (tIndividualShipSystem*)list->mGetNextListMember( system ) )
		{
			if( system->vfunction82() == param_1 )
				// HYPOTHESIS: slot 83 takes a char (the byte at +0x44 starts at 5); its shared
				// declaration says bool, so the byte is passed through unconverted.
				system->vfunction84( *(bool*)&param_2 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0044d335
char tShipSystemsExt::vfunction159( int param_1 )
{
	return m9bc[param_1];
}

// FUNCTION: STARFLEETOP 0x0044d343
void tShipSystemsExt::vfunction172( short param_1, std::string param_2 )
{
	m9c4[param_1].assign( param_2 );
}

// HYPOTHESIS: the pointer at m584 + 0x70 (+0x5f4) names an object that holds six ship systems from
// +0x5c on, as vfunction101 to vfunction106 read them.
// FUNCTION: STARFLEETOP 0x0044d38c
void tShipSystemsExt::fn_0044d38c( int param_1 )
{
	if( m6ac != 0 && (tEntity*)m6ac == g_008e1060.mGetPlayersControledEntity() )
	{
		char* p = *(char**)( m584 + 0x70 );
		if( p != 0 )
		{
			int message;
			tIndividualShipSystem* system;
			switch( param_1 )
			{
			case 1:
				if( ma04 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x5c );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma04 = 1;
				message = 0x28;
				break;
			case 2:
				if( ma05 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x60 );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma05 = 1;
				message = 0x29;
				break;
			case 4:
				if( ma06 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x64 );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma06 = 1;
				message = 0x2a;
				break;
			case 8:
				if( ma07 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x68 );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma07 = 1;
				message = 0x2b;
				break;
			case 0x10:
				if( ma08 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x6c );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma08 = 1;
				message = 0x2c;
				break;
			case 0x20:
				if( ma09 )
					return;
				system = *(tIndividualShipSystem**)( p + 0x70 );
				if( system == 0 || system->vfunction10() != 0 )
					return;
				ma09 = 1;
				message = 0x2d;
				break;
			default:
				return;
			}
			g_p0096d5d8->fn_00510a85( message );
		}
	}
}

// Picks the phaser that takes a hit: one with the highest priority or, on every third hit, the
// lowest, at random among equals.
// HYPOTHESIS: the object at 0x0090be9c is a tCRandomSequence, as in 0x004da4b6.
// FUNCTION: STARFLEETOP 0x0044d50b
char tShipSystemsExt::fn_0044d50b( short param_1, char param_2 )
{
	char result = 0;
	m954++;
	m958++;
	int chosen = 0;
	int count = 0;
	int best = 0;
	if( m954 == 3 )
		best = 1000;

	FILE* file = 0;
	if( g_0090b4c5 )
		file = fopen( "DACWeaponHit.txt", "a+" );

	int i;
	for( i = 0x3b; i <= 0x49; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction56() > 0 && weapon->vfunction131( param_1 ) == true && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( file )
			{
				fprintf( file, "----------------------------\n" );
				fprintf( file, "Priority: %i\n", priority );
			}
			if( m954 == 3 )
			{
				if( priority < best )
				{
					best = priority;
					chosen = i;
				}
			}
			else
			{
				if( ( weapon->field_cc < 0 ? 1 : weapon->field_cc ) > best )
				{
					best = priority;
					chosen = i;
				}
			}
		}
	}

	if( chosen == 0 )
	{
		m954--;
		if( file )
		{
			fprintf( file, "No phaser available for hit\n" );
			fclose( file );
		}
		return 0;
	}

	if( m954 == 3 )
		m954 = 0;

	if( file )
	{
		fprintf( file, "----------------------------\n" );
		fprintf( file, "Originally chosen phaser: #%i\n", chosen );
		fprintf( file, "Priority: %i\n", best );
	}

	for( i = 0x3b; i <= 0x49; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction56() > 0 && weapon->vfunction131( param_1 ) == true && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
		}
	}

	if( file )
		fprintf( file, "Number of equal priority phasers (random factor): %i\n", count );

	int pick = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( count ) + 1;
	count = 0;

	if( file )
		fprintf( file, "Randomly chose phaser: #%i\n", pick );

	for( i = 0x3b; i <= 0x49; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction56() > 0 && weapon->vfunction131( param_1 ) == true && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
			if( count == pick )
			{
				chosen = i;
				i = 0x4a;
			}
		}
	}

	if( file )
	{
		fprintf( file, "Final phaser hardpoint chosen: #%i\n", chosen );
		fprintf( file, "---------------------------\n\n" );
		fclose( file );
	}

	if( chosen >= 0x3b )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[chosen] );
		if( weapon != 0 && weapon->vfunction56() > 0 && weapon->vfunction131( param_1 ) == true && !weapon->vfunction97() )
		{
			weapon->vfunction53( param_2 );
			result = 1;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0044d8fe
char tShipSystemsExt::fn_0044d8fe( char param_1 )
{
	char result = 0;
	int chosen = 0;
	int count = 0;
	int best = 0;
	FILE* file = 0;
	if( g_0090b4c5 )
	{
		file = fopen( "DACWeaponHit.txt", "a+" );
		if( file )
		{
			fprintf( file, "----------------------------\n" );
			fprintf( file, "Checking for weapon hit...\n" );
		}
	}

	m95c++;
	if( m95c % 3 == 0 )
		best = 1000;

	int i;
	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction31() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( file )
			{
				fprintf( file, "Priority %i...\n", priority );
				fprintf( file, "Hardpoint #: %i\n", i );
				fprintf( file, "Dmg Priority: %i\n", priority );
				fprintf( file, "Current Priority: %i\n", best );
			}
			if( m95c % 3 == 0 )
			{
				if( priority < best )
				{
					best = priority;
					chosen = i;
				}
			}
			else
			{
				if( ( weapon->field_cc < 0 ? 1 : weapon->field_cc ) > best )
				{
					best = priority;
					chosen = i;
				}
			}
		}
	}

	if( chosen == 0 )
	{
		m95c--;
		if( file )
		{
			fprintf( file, "No weapon available for hit\n" );
			fclose( file );
		}
		return 0;
	}

	if( file )
	{
		fprintf( file, "Initial weapon hit pass results:\n" );
		fprintf( file, "Originally selected weapon to damage - %i\n", chosen );
		fprintf( file, "Damage priority of selected weapon   - %i\n", best );
	}

	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction31() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
		}
	}

	int pick = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( count ) + 1;
	if( file )
	{
		fprintf( file, "Randomizing:\n" );
		fprintf( file, "Number of equal priority hardpoints (randomfactor): %i\n", count );
		fprintf( file, "Random result to be chose (randomweapon): %i\n", pick );
	}

	count = 0;
	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction31() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
			if( count == pick )
			{
				chosen = i;
				i = 0x3b;
			}
		}
	}

	if( file )
		fprintf( file, "Chose hardpoint: #%i\n", chosen );

	if( chosen >= 0x31 )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[chosen] );
		if( weapon != 0 && weapon->vfunction31() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() && weapon->vfunction13() != 0x18 )
		{
			if( file )
			{
				fprintf( file, "Damaging weapon: %i\n", chosen );
				fprintf( file, "Health before: %i\n", weapon->vfunction56() );
			}
			weapon->vfunction53( param_1 );
			result = 1;
			if( file )
				fprintf( file, "Health after: %i\n", weapon->vfunction56() );
		}
	}
	if( file )
	{
		fprintf( file, "Leaving weapon routine.\n" );
		fprintf( file, "---------------------------\n\n" );
		fclose( file );
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0044dd86
char tShipSystemsExt::fn_0044dd86( char param_1 )
{
	char result = 0;
	int chosen = 0;
	int count = 0;
	int best = 0;
	FILE* file = 0;
	if( g_0090b4c5 )
	{
		file = fopen( "DACWeaponHit.txt", "a+" );
		if( file )
		{
			fprintf( file, "----------------------------\n" );
			fprintf( file, "Checking for weapon hit...\n" );
		}
	}

	m95c++;
	if( m95c % 3 == 0 )
		best = 1000;

	int i;
	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction32() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( file )
			{
				fprintf( file, "Priority %i...\n", priority );
				fprintf( file, "Hardpoint #: %i\n", i );
				fprintf( file, "Dmg Priority: %i\n", priority );
				fprintf( file, "Current Priority: %i\n", best );
			}
			if( m95c % 3 == 0 )
			{
				if( priority < best )
				{
					best = priority;
					chosen = i;
				}
			}
			else
			{
				if( ( weapon->field_cc < 0 ? 1 : weapon->field_cc ) > best )
				{
					best = priority;
					chosen = i;
				}
			}
		}
	}

	if( chosen == 0 )
	{
		m95c--;
		if( file )
		{
			fprintf( file, "No drone available for hit\n" );
			fclose( file );
		}
		return 0;
	}

	if( file )
	{
		fprintf( file, "Initial drone hit pass results:\n" );
		fprintf( file, "Originally selected drone to damage - %i\n", chosen );
		fprintf( file, "Damage priority of selected drone   - %i\n", best );
	}

	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction32() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
		}
	}

	int pick = ((tCRandomSequence*)g_0090be9c)->mGetRandomInteger( count ) + 1;
	if( file )
	{
		fprintf( file, "Randomizing:\n" );
		fprintf( file, "Number of equal priority hardpoints (randomfactor): %i\n", count );
		fprintf( file, "Random result to be chose (randomweapon): %i\n", pick );
	}

	count = 0;
	for( i = 0x31; i <= 0x3a; i++ )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[i] );
		if( weapon != 0 && weapon->vfunction32() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			int priority = weapon->field_cc < 0 ? 1 : weapon->field_cc;
			if( weapon->vfunction134() )
				priority--;
			if( priority == best )
				count++;
			if( count == pick )
			{
				chosen = i;
				i = 0x3b;
			}
		}
	}

	if( file )
		fprintf( file, "Chose hardpoint: #%i\n", chosen );

	if( chosen >= 0x31 )
	{
		tBaseWeapon* weapon = dynamic_cast<tBaseWeapon*>( ((tIndividualShipSystem**)m584)[chosen] );
		if( weapon != 0 && weapon->vfunction32() == true && weapon->vfunction56() > 0 && !weapon->vfunction97() )
		{
			if( file )
			{
				fprintf( file, "Damaging drone: %i\n", chosen );
				fprintf( file, "Health before: %i\n", weapon->vfunction56() );
			}
			weapon->vfunction53( param_1 );
			result = 1;
			if( file )
				fprintf( file, "Health after: %i\n", weapon->vfunction56() );
		}
	}
	if( file )
	{
		fprintf( file, "Leaving drone routine.\n" );
		fprintf( file, "---------------------------\n\n" );
		fclose( file );
	}
	return result;
}
