// Unit:      unsorted/tPlayerInfoPanel.cpp
// Functions: 0x005fe97e to 0x005fec3d, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/BaseTypes.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_004D3143.h"

class tObject_005391b0;
class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

namespace nSwitch
{
	class tAsyncProcedure;
};

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it; the original inlines it in 0x005fea63.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x005fe99a.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in Source/MetaClient/MetaClientMap/MetaViewPortHandler.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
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

// The SDK's inline guard destructor, in the form tClientCharacter.cpp claims as the game's copy
// (0x00429a18).
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// HYPOTHESIS: the base is the class whose destructor 0x006075e2 this class's destructor ends in;
// only its size (up to this class's first member) and the optex 0x005fec24 locks are taken from
// these bytes.
class tMetaClientPanel
{
public:
	virtual ~tMetaClientPanel();
	// HYPOTHESIS: declared for the offsets of the calls to 11 and 13; the order of the overrides
	// and the destructor, and every signature but slot 4's result, are not recovered.
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	// HYPOTHESIS: slot 11's parameter types are those 0x005fea63 passes.
	virtual void vfunction11( int32 param_1, tCallback< nSwitch::tAsyncProcedure** >* param_2 );
	virtual void vfunction12();
	virtual void vfunction13();

protected:
	int8u field_4[0xb8 - 0x4];
	tOptex field_b8;
	int8u field_cc[0xd8 - 0xcc];
};

class tPlayerInfoPanel : public tMetaClientPanel
{
public:
	virtual ~tPlayerInfoPanel();
	virtual bool vfunction4();
	virtual void vfunction5();
	// The members vfunction5 binds its two callbacks to.
	void fn_005ff6e1( nSwitch::tAsyncProcedure** result );
	void fn_005ff745( nSwitch::tAsyncProcedure** result );
	// HYPOTHESIS: eight unused argument words (the original pops 0x20 bytes); their types are not
	// recovered.
	virtual void fn_005fec24( long, long, long, long, long, long, long, long );
	// The vtable at 0x007b5b7c holds 0x005fec24 at +0x38 and this at +0x3c.
	virtual void fn_005fec3d();
	// HYPOTHESIS: the slots at +0x40 to +0x4c; 0x005feaf3 passes the results of the first two as
	// the last two arguments of fn_004d3278. The signature at +0x48 is not recovered.
	virtual long vfunction16();
	virtual long vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	// HYPOTHESIS: takes an element of field_d8 and returns the pointer kept in field_f8.
	void* fn_005ff67b( void* param_1 );
	// HYPOTHESIS: the members 0x005fec3d calls in turn; results, if any, are unused there.
	void fn_005fed98();
	void fn_005fee7f();
	void fn_005fef88();
	void fn_005ff141();
	void fn_005ff35b();
	void fn_005ff451();

protected:
	fn_005717f7_vector field_d8;
	std::vector< std::string > field_e8;
	fn_005717f7_vector field_f8;
	// HYPOTHESIS: the pointee is the class whose Delete instantiation 0x005ff84a is.
	tSingleAccessWrapper< tObject_005391b0 > field_108;
};

// FUNCTION: STARFLEETOP 0x005fe97e
// FUNCTION: STARFLEETOP 0x005fe99a
tPlayerInfoPanel::~tPlayerInfoPanel()
{
}

// FUNCTION: STARFLEETOP 0x005fea19
bool tPlayerInfoPanel::vfunction4()
{
	tOptex::tGuard guard( &field_b8 );
	vfunction13();
	return false;
}

// FUNCTION: STARFLEETOP 0x005fea63
void tPlayerInfoPanel::vfunction5()
{
	tOptex::tGuard guard( &field_b8 );
	vfunction11( 0, new tMemberCallback< tPlayerInfoPanel, nSwitch::tAsyncProcedure** >( this, fn_005ff6e1 ) );
	vfunction11( 1, new tMemberCallback< tPlayerInfoPanel, nSwitch::tAsyncProcedure** >( this, fn_005ff745 ) );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005feaf3
void tPlayerInfoPanel::vfunction19()
{
	tOptex::tGuard guard( &field_b8 );
	for ( std::vector< std::string >::iterator it = field_e8.begin(); it != field_e8.end(); ++it )
	{
		const char* name = it->c_str();
		fn_004d3ef7_object* control = fn_004d3278( (long) name, 0, 0, 0, 0, vfunction17(), vfunction16() );
		( (fn_00571a58_owner*) &field_d8 )->fn_00571a69( (int) &control );
		fn_004d3340( it->c_str() );
	}
	for ( void** p = field_d8.m_first; p != field_d8.m_last; ++p )
	{
		void* item = fn_005ff67b( *p );
		( (fn_00571a58_owner*) &field_f8 )->fn_00571a69( (int) &item );
	}
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005fec24
void tPlayerInfoPanel::fn_005fec24( long, long, long, long, long, long, long, long )
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x005fec3d
void tPlayerInfoPanel::fn_005fec3d()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005fed98();
	fn_005fee7f();
	fn_005fef88();
	fn_005ff141();
	fn_005ff35b();
	fn_005ff451();
	guard.Leave();
}
