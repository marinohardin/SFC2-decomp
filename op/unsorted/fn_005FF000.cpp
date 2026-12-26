// Unit:      unsorted/fn_005FF000.cpp
// Functions: 0x005ff141 to 0x005ff8c7, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAccessPointer_0060422e.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nAsyncClientPlayerProcedures__tTurnBreak.h"
#include "unsorted/tPlayerInfoPanel.h"
#include "unsorted/nAsyncClientPlayerProcedures__tInitialize.h"

#include "unsorted/fn_004D3143.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tGauge.h"

class tObject_005391b0;

// HYPOTHESIS: what Delete destroys, through a virtual destructor in the first slot; the exe folds
// this Delete for wrappers of several classes, so the one named here is a stand-in.
class fn_005ff84a_pointee
{
public:
	virtual ~fn_005ff84a_pointee();
};

template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();

void fn_004d3331( const char *name );
void fn_004d3340( const char *name );

extern "C" int atexit(void (*func)(void));

// The SDK's inline bodies of the scoped lock and tOptex::Leave, as in unsorted/fn_005A3000.cpp.
// MATCH-ONLY: the throw() on Leave, without which the build sets an unwind state before it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: two more copies of the access pointer's destructor (0x0060422e); their classes are
// not recovered. Done is folded, so it is named through tAccessPointer_0060422e.
class tAccessPointer_005ff7f4
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff7f4();
};

class tAccessPointer_005ff81f
{
public:
	tOptex	field_00;
	~tAccessPointer_005ff81f();
};

// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// HYPOTHESIS: another copy of the destructor of the SDK's tSingleAccessWrapper<tObject_005391b0>
// (the pointer, then the tOptex); it calls that instance's Delete (0x005ff84a).
class tSingleAccessWrapper_005ff7c5
{
public:
	~tSingleAccessWrapper_005ff7c5();

	void*	fpPointer;
	tOptex	fPointerOptex;
};

// FUNCTION: STARFLEETOP 0x005ff5bb
void tPlayerInfoPanel::fn_005ff5bb( long index )
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d3331( field_e8[index].c_str() );
}

// FUNCTION: STARFLEETOP 0x005ff61b
void tPlayerInfoPanel::fn_005ff61b( long index )
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d3340( field_e8[index].c_str() );
}

// FUNCTION: STARFLEETOP 0x005ff67b
void* tPlayerInfoPanel::fn_005ff67b( void* param_1 )
{
	field_b8.Enter();
	tGauge* gauge = dynamic_cast<tGauge *>( (tVisObject *)param_1 );
	if( !gauge )
	{
		for( tObjBase* child = ( (tVisObject *)param_1 )->field_24; child && !gauge; child = child->field_04 )
			gauge = dynamic_cast<tGauge *>( child );
	}
	field_b8.Leave();
	return gauge;
}

// MATCH-ONLY: defined here so the three functions above call Leave out of line.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x005ff6e1
void tPlayerInfoPanel::fn_005ff6e1( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientPlayerProcedures::tInitialize( (fn_005fe093_class*)this );
}

// FUNCTION: STARFLEETOP 0x005ff745
void tPlayerInfoPanel::fn_005ff745( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientPlayerProcedures::tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005ff7c5
tSingleAccessWrapper_005ff7c5::~tSingleAccessWrapper_005ff7c5()
{
	((tSingleAccessWrapper<tObject_005391b0>*)this)->Delete();
}

// FUNCTION: STARFLEETOP 0x005ff7f4
tAccessPointer_005ff7f4::~tAccessPointer_005ff7f4()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// FUNCTION: STARFLEETOP 0x005ff81f
tAccessPointer_005ff81f::~tAccessPointer_005ff81f()
{
	((tAccessPointer_0060422e*)this)->Done();
}

// FUNCTION: STARFLEETOP 0x005ff84a
template<> void tSingleAccessWrapper<tObject_005391b0>::Delete()
{
	fPointerOptex.Enter();
	if( fpPointer )
	{
		delete (fn_005ff84a_pointee*)fpPointer;
		fpPointer = 0;
	}
	fPointerOptex.Leave();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8af
void fn_005ff8af()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8bb
void fn_005ff8bb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ff8c7
void fn_005ff8c7()
{
	atexit(fn_004bd431);
}
