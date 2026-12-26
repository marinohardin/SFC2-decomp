#include "Common/Callback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/Thread.h"

#include <list>
#include <vector>

#include "Switch/SwitchDirectory.h"
// The classes are in Switch/SwitchDirectory.h; empty lines keep the line numbers.
#include "unsorted/nSwitch__tInvalidSwitchID.h"











































































namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x0071f160
bool nSwitch::tSwitchDirectory::fn_0071f160()
{
	if( fCentralSwitch )
		return true;

	// The reconstructed SmartPtr header defines Get but only declares IsValid.
	if( !fpDefaultPipe.Get() )
	{
		nException::tValidationFailed failed( "fpDefaultPipe.IsValid()", __FILE__, 99 );
		failed.ReportException();
	}
	return fpDefaultPipe.Get()->vfunction3();
}

// FUNCTION: STARFLEETOP 0x0071f1d0
void nSwitch::tSwitchDirectory::fn_0071f1d0()
{
	fShutdownMode = kShutingDown;
	if( fCentralSwitch )
	{
		tSingleAccessWrapper< PipeList >::iPtr pipes = field_58.Lock();
		for( PipeList::iterator it = pipes->begin(); it != pipes->end(); ++it )
		{
			if( it->Get() )
				it->Get()->vfunction4();
		}
		pipes.Done();
	}
	if( fpDefaultPipe.Get() )
		fpDefaultPipe.Get()->vfunction4();
}

// FUNCTION: STARFLEETOP 0x0071f3b0
bool nSwitch::tSwitchDirectory::fn_0071f3b0()
{
	if( fShutdownMode == kShutdownComplete )
		return true;

	if( fShutdownMode != kShutingDown )
	{
		nException::tValidationFailed failed( "fShutdownMode == kShutingDown", __FILE__, 140 );
		failed.ReportException();
	}

	bool done = true;
	if( fCentralSwitch )
	{
		tSingleAccessWrapper< PipeList >::iPtr pipes = field_58.Lock();
		PipeList::iterator it = pipes->begin();
		while( done && it != pipes->end() )
		{
			if( it->Get() )
				done = it->Get()->vfunction5();
			++it;
		}
		pipes.Done();
	}
	if( !done )
		return false;
	if( fpDefaultPipe.Get() )
		done = fpDefaultPipe.Get()->vfunction5();
	if( done && field_10 > 0 )
		done = false;
	if( done )
		fShutdownMode = kShutdownComplete;
	return done;
}

// FUNCTION: STARFLEETOP 0x0071f630
void nSwitch::tSwitchDirectory::fn_0071f630( long value )
{
	field_30 = value;
}

// FUNCTION: STARFLEETOP 0x0071fd50 ??0tInvalidSwitchID@nSwitch@@QAE@ABV01@@Z

// MATCH-ONLY: emits the compiler's copy constructor of tInvalidSwitchID (0x0071fd50), which the
// original's unit has for what it throws; no throwing function of this unit is written yet.
void fn_0071fd50_emit( const nSwitch::tInvalidSwitchID& error )
{
	throw error;
}

// FUNCTION: STARFLEETOP 0x0071fe60
std::list< tCallback< long >* >::iterator nSwitch::tSwitchDirectory::fn_0071fe60( tCallback< long >* callback )
{
	field_e8.push_front( callback );
	return field_e8.begin();
}

// FUNCTION: STARFLEETOP 0x0071fed0
void nSwitch::tSwitchDirectory::fn_0071fed0( std::list< tCallback< long >* >::iterator it )
{
	field_e8.erase( it );
}

// FUNCTION: STARFLEETOP 0x00720220
void nSwitch::tSwitchDirectory::fn_00720220()
{
	for( std::list< tCallback< long >* >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		(*it)->Callback( 0 );
	}
}

}
