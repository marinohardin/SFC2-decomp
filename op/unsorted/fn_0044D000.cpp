#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_00510a85_object.h"
#include <stdio.h>

extern char g_0090b4c5;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the callee pops its arguments (ret 0x14) and ecx is unused; this may be a member
// function that does not use this. The parameters' types.
// FUNCTION: STARFLEETOP 0x0044d272
void __stdcall fn_0044d272( int param_1, short param_2, int param_3, unsigned short param_4, int param_5 )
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
