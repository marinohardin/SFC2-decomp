// Unit:      unsorted/fn_005FECA4.cpp
// Functions: 0x005feca4 to 0x005fef88, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/tPlayerInfoPanel.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCurrentTime.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0058F000.cpp does.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c39d68;
extern fn_0060810e_entry g_0087a270;

// FUNCTION: STARFLEETOP 0x005feca4
fn_0060810e_entry* fn_005feca4()
{
	tOptex::tGuard guard( &g_00c39d68 );

	return &g_0087a270;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087a2c0;

// FUNCTION: STARFLEETOP 0x005fecbf
int fn_005fecbf()
{
	tOptex::tGuard guard( &g_00c39d68 );

	return g_0087a2c0;
}

// The SDK's inline tOptex destructor, as in unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
// MATCH-ONLY: the SDK declares no throw(); the original sets no unwind state before the call.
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

// MATCH-ONLY: the exe folds the wrapper's Lock (0x0042c709) and the pointer's operator*
// (0x00604259); the casts name each by its one symbol. The depth of 1 expands the access
// pointer's destructor and leaves the tOptex destructor it reaches as a call.
#pragma inline_depth( 1 )
// FUNCTION: STARFLEETOP 0x005fecdf
tCurrentTime tPlayerInfoPanel::fn_005fecdf()
{
	return (tCurrentTime&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_108 ).Lock();
}

// FUNCTION: STARFLEETOP 0x005fed42
void tPlayerInfoPanel::fn_005fed42( c_004280f1* param_1 )
{
	(tCurrentTime&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_108 ).Lock() = *(const tCurrentTime*)param_1;
}
#pragma inline_depth()
