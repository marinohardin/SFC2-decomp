#include "unsorted/nAsyncDatabaseProcedure__tKillOldCharacters.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054340c_owner.h"
#include "Common/Settings.h"
#include <time.h>

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

namespace nAsyncDatabaseProcedure
{

// tKillOldCharacters is in unsorted/nAsyncDatabaseProcedure__tKillOldCharacters.h; empty lines keep the line numbers.






// the original's body is empty; the bytes are the vtable store and the jump to the
// base destructor, and this definition scores 100% exact.
// FUNCTION: STARFLEETOP 0x00563db8
// FUNCTION: STARFLEETOP 0x00563dd4
tKillOldCharacters::~tKillOldCharacters()
{
}

// FUNCTION: STARFLEETOP 0x00563ddf
void tKillOldCharacters::fn_00563ddf( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	std::vector<tServCharacter> characters;
	fpAsyncDatabase->vfunction8( &characters, true );

	time_t now = time( NULL );
	long maximumInactivity;
	fn_005d481f()->GetValue( "Character/General/PlayerMaximumInactivity", &maximumInactivity );

	std::vector<nDatabase::tID> ids;
	std::vector<tServCharacter>::iterator i;
	for( i = characters.begin(); i != characters.end(); i++ )
	{
		// HYPOTHESIS: 0x00543455 reads the time at +0x58; it is declared on the record's other
		// name, fn_005430ad_owner.
		int days = difftime( now, ((fn_005430ad_owner*)i)->fn_00543455() ) * ( 1.0 / ( 24 * 60 * 60 ) );
		if( days > maximumInactivity )
		{
			ids.push_back( i->GetID() );
		}
	}

	if( ids.size() > 0 )
	{
		// HYPOTHESIS: the vector's range erase 0x0053fd7e is named on fn_0054340c_owner, the
		// placeholder for the same 0x160-byte element.
		((std::vector<fn_0054340c_owner>&)characters).clear();
		fpAsyncDatabase->vfunction3( ids, &characters, false );
		for( i = characters.begin(); i != characters.end(); i++ )
		{
			if( !i->fn_005433dd() )
			{
				fpAsyncDatabase->vfunction51( i );
			}
			else
			{
				fpAsyncDatabase->vfunction58( i );
			}
		}
	}
}

}
