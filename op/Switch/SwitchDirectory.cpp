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
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/tJobManager.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"

// MATCH-ONLY: the pipe list's Lock is a body the linker shares; the symbol table names it for the
// job manager's list, so 0x0071f1d0 uses the pointer under that type.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

template< typename tPtrType >
inline void tSingleAccessWrapper<tPtrType>::Done() const
{
	fPointerOptex.Leave();
}

template<> inline fn_0071bcf0_list* tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator->()
{
	tOptex::tGuard guard( &fAccess );
	return fPointer;
}

// MATCH-ONLY: tOptex::tGuard with its destructor in view. The original expands that destructor in
// Done only and calls it (0x00429a18) everywhere else in 0x0071f1d0 and 0x0071f3b0.
class fn_0071f1d0_guard
{
public:
	fn_0071f1d0_guard( tOptex* optex ) : fOptex( optex ) { fNeedToLeave = true; fOptex->Enter(); }
	~fn_0071f1d0_guard() { if( fNeedToLeave ) fOptex->Leave(); }

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

template<> inline void tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::Done()
{
	fn_0071f1d0_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// MATCH-ONLY: the destructor's own copy of Done, whose guard's constructor (0x0042a0e4) is a call.
template<> inline tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::~tAccessPointer()
{
	fn_0042a0e4_guard guard( &fAccess );
	if( fPointer != NULL )
	{
		fPointerGuard->Done();
		fPointer = NULL;
	}
}

// MATCH-ONLY: the scalar's assignment with its SetVal (0x00722760) kept a call, which VC6 would
// expand here.
class fn_00722760_scalar : public tInterlockedScalar< nSwitch::tSwitchDirectory::eShutdownMode >
{
public:
	void fn_00722760( const nSwitch::tSwitchDirectory::eShutdownMode& newValue );
	void Set( nSwitch::tSwitchDirectory::eShutdownMode value )
	{
		tResourceGuard::tGuard guard( fResourceGuard );
		fn_00722760( value );
	}
	// MATCH-ONLY: the scalar's conversion to its value, a call (0x007226f0) in 0x0071f3b0.
	nSwitch::tSwitchDirectory::eShutdownMode fn_007226f0() const;
};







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

// HYPOTHESIS: every byte agrees; the difference is the name of the guard's destructor (0x00429a18),
// which a fuzzy library match in the harness's evidence gives to another class.
// FUNCTION: STARFLEETOP 0x0071f1d0
void nSwitch::tSwitchDirectory::fn_0071f1d0()
{
	( (fn_00722760_scalar&)fShutdownMode ).Set( kShutingDown );
	if( fCentralSwitch )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				it->Get()->vfunction4();
		}
		pipes.Done();
	}
	if( fpDefaultPipe.Get() )
		fpDefaultPipe.Get()->vfunction4();
}

// HYPOTHESIS: every byte agrees; the difference is the guard destructor's name, as in 0x0071f1d0.
// FUNCTION: STARFLEETOP 0x0071f3b0
bool nSwitch::tSwitchDirectory::fn_0071f3b0()
{
	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() == kShutdownComplete )
		return true;

	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() != kShutingDown )
	{
		nException::tValidationFailed failed( "fShutdownMode == kShutingDown", __FILE__, 140 );
		failed.ReportException();
	}

	bool done = true;
	if( fCentralSwitch )
	{
		fn_0071bcf0_wrapper::iPtr pipes = ( (fn_0071bcf0_wrapper&)field_58 ).Lock();
		for( PipeList::iterator it = ( (PipeList*)pipes.operator->() )->begin(); done && it != ( (PipeList*)pipes.operator->() )->end(); ++it )
		{
			if( it->Get() )
				done = it->Get()->vfunction5();
		}
		pipes.Done();
	}
	if( done )
	{
		if( fpDefaultPipe.Get() )
			done = fpDefaultPipe.Get()->vfunction5();
	}
	if( done )
	{
		if( field_10 > 0 )
			done = false;
		else
			fShutdownMode = kShutdownComplete;
	}
	return done;
}

// FUNCTION: STARFLEETOP 0x0071f630
void nSwitch::tSwitchDirectory::fn_0071f630( long value )
{
	field_30 = value;
}

// FUNCTION: STARFLEETOP 0x0071fa30
void nSwitch::tSwitchDirectory::fn_0071fa30( long switchID )
{
	if( ( (const fn_00722760_scalar&)fShutdownMode ).fn_007226f0() )
	{
		nLog::report( nLog::warning << "Close Switch " << switchID << " receved during shutdown" );
		return;
	}
	tThreadPool::Instance()->QueueWorkItem( field_0c, switchID );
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
