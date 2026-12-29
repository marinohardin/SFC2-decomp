// Unit:      unsorted/tMapCtlrS.cpp

#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/fn_0054b3b5_Vec.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view and throw(), which Optex.h
// does not declare: the original sets no unwind state before calling the game's copy (0x004296c8).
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

// MATCH-ONLY: inline in the SDK, as in Meta/Servers/Map/MapCtlrS.cpp.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// Defined in unsorted/fn_0053D691.cpp and unsorted/fn_0045275F.cpp.
template<> std::vector< nDatabase::tID >::~vector();
template<> std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::~vector();

// MATCH-ONLY: the destructor is called by the name 0x0054b3b5 is claimed under, as in
// unsorted/nStoredProcedureArguments__tAllMetaMapHexesRequest__tResponse_00565053.cpp.
template<> inline std::vector< tMetaMapHex >::~vector()
{
	( (fn_0054b3b5_Vec*)this )->fn_0054b3b5();
}

// FUNCTION: STARFLEETOP 0x005b72c2
tMapCtlrS* tMapCtlrS::scalar_deleting_destructor( unsigned char flags )
{
	this->tMapCtlrS::~tMapCtlrS();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x005b72e8
tMapCtlrS::~tMapCtlrS()
{
	tOptex::tGuard guard( &m_18 );

	m_5d4.Delete();
	m_5f4.Delete();
	delete m_5ec;
	delete m_5f0;

	guard.Leave();
}
