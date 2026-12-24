#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"
#include <stdio.h>

extern char g_0090b4c5;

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
