// Unit:      unsorted/fn_0059A000.cpp
// Functions: 0x0059a137 to 0x0059a416, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "Common/Thread/Optex.h"

// MATCH-ONLY: the destructor restated with throw(), which Optex.h does not declare: the original's
// ~fn_0059a25d_Object stores no try state before calling it. Its body is the one at 0x004296c8.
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

// HYPOTHESIS: the class is not named by the exe; only its first member, an unsigned value, is known.
class fn_0059a172_Object
{
public:
	bool fn_0059a172(unsigned long value) const;

	unsigned long m_00;
};

// HYPOTHESIS: the class is not named by the exe; only its destructor, the thunk at 0x0059a468, is known.
class fn_0059a468_Object
{
public:
	~fn_0059a468_Object();
};

// HYPOTHESIS: the class is not named by the exe; an owned object at +0x00 and an optex at +0x04,
// outliving the call to 0x0059a416.
class fn_0059a25d_Object
{
public:
	~fn_0059a25d_Object();
	void fn_0059a416();

	fn_0059a468_Object* m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x0059a172
bool fn_0059a172_Object::fn_0059a172(unsigned long value) const
{
	bool below = m_00 < value;
	return below;
}

// FUNCTION: STARFLEETOP 0x0059a25d
fn_0059a25d_Object::~fn_0059a25d_Object()
{
	fn_0059a416();
}

// HYPOTHESIS: the analysis names 0x0059a28c and 0x0059a2ec slots of
// tMemberCallback<tCharacterCtlrS,nSwitch::tAddress::tStatusChangeInfo>;
// fn_0057a96e_info stands in for tStatusChangeInfo.
#include "unsorted/fn_0057a96e_info.h"
#include "Common/MemberCallback.h"

#include "unsorted/tCharacterCtlrS.h"
// The class is in unsorted/tCharacterCtlrS.h; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x0059a28c
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::operator()( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// HYPOTHESIS: the bodies are identical, so which of 0x0059a28c and 0x0059a2ec is operator() and which Callback is a guess from their order.
// FUNCTION: STARFLEETOP 0x0059a2ec
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::Callback( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

template class tMemberCallback<tCharacterCtlrS, fn_0057a96e_info>;

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0059a3cf.
struct fn_0059a3cf_elem
{
	fn_0059a3cf_elem(const fn_0059a3cf_elem&);
};

// FUNCTION: STARFLEETOP 0x0059a3a2
void fn_0059a3a2(fn_0059a3cf_elem* _P, const fn_0059a3cf_elem& _V)
{
	new ((void*)_P) fn_0059a3cf_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0059a416
void fn_0059a25d_Object::fn_0059a416()
{
	m_04.Enter();
	if (m_00 != 0) {
		delete m_00;
		m_00 = 0;
	}
	m_04.Leave();
}
