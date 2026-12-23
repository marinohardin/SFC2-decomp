#include "unsorted/tShipSystemsExt.h"
#include "unsorted/tIndividualShipSystem.h"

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
