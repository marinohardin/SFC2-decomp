#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/tMetaClientChatCtlrC.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/fn_004D3143.h"
#include "Common/Settings.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_00426988_Class.h"
#include "unsorted/fn_004bf6b9_owner.h"
#include "unsorted/fn_005cf073_owner.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_005fc7bc_owner.h"
#include "unsorted/tListBox_Base.h"
#include <string>

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0042C000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer() { reinterpret_cast<tAccessPointer_0060422e*>( this )->Done(); }

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005fc090
tMetaClientChatPanel::tMetaClientChatPanel() :
	field_d8( 0 ),
	field_dc( 0 ),
	field_e0( 0 )
{
	fn_005d481f()->GetValue( "ServerSetup/Clients/ChatClient", &field_f8 );
	if( field_f8 )
	{
		field_d8 = new tMetaClientChatCtlrC( this, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b() );
	}
}

// FUNCTION: STARFLEETOP 0x005fc1b5
// FUNCTION: STARFLEETOP 0x005fc1d1
tMetaClientChatPanel::~tMetaClientChatPanel()
{
	tOptex::tGuard guard( &field_b8 );

	delete field_d8;
	field_d8 = 0;
}

// FUNCTION: STARFLEETOP 0x005fc25a
bool tMetaClientChatPanel::fn_slot3( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_005d3c14();
	guard.Leave();
	return false;
}

void fn_004be0d0();
void fn_004be3e3();
void fn_004d353e( long arg1, long arg2 );
void fn_005fc416();
void fn_005fc430();

extern fn_004bf6b9_owner g_009254f8;
#include "unsorted/g_00c39a70_Owner.h"



// MATCH-ONLY: 0x005fc416 and 0x005fc430 are claimed as free functions; the original passes them
// the panel in ecx, as members, so the casts do.
typedef void (__fastcall *fn_005fc307_function)( tMetaClientChatPanel* );

// MATCH-ONLY: 0x004d353e is claimed as void; the cast reads its result, the control found.
// FUNCTION: STARFLEETOP 0x005fc307
void tMetaClientChatPanel::fn_slot18( void )
{
	tOptex::tGuard guard( &field_b8 );

	if( reinterpret_cast< fn_005fc7bc_owner* >( this )->fn_005fc7bc() )
	{
		fn_004d31ed( g_00c39a70_Owner::g_s00c39a70.c_str(), 1, 0, 800, 600 );
		tVisObject* list = (tVisObject*) g_009254f8.fn_004cb602( 0x10c00 );
		field_e4 = dynamic_cast< tListBox_Base* >( list );
		field_e0 = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) g_00c39a70_Owner::g_s00c39a70.c_str(), (long) g_00c39a70_Owner::g_s00c39a58.c_str() );
		reinterpret_cast< tVarButtonGroup* >( field_e0 )->fn_004b54ba();
		field_e0->vfunction24( tString( "" ) );

		switch( field_dc )
		{
		case 0:
			( (fn_005fc307_function) fn_005fc416 )( this );
			break;
		case 1:
			( (fn_005fc307_function) fn_005fc430 )( this );
			break;
		}
	}

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005fc416
void fn_005fc416()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e5ee7( 0 );
	fn_004be3e3();
}

// FUNCTION: STARFLEETOP 0x005fc430
void fn_005fc430()
{
	fn_00607d61()->dc_GetMapPanel()->fn_005e5ee7( 1 );
	fn_004d31ed( g_00c39a70_Owner::g_s00c39a48.c_str(), 1, 0, 800, 600 );
	fn_004be0d0();
}

// HYPOTHESIS: the slots of the control at +0xe0 that 0x005fc4d3 tests; both return a bool there,
// where tVisObject.h declares an int (+0x24) and nothing (+0x54).
class fn_005fc4d3_field_e0
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual bool vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual bool vfunction22();
};

// MATCH-ONLY: the getter of +0xd8 is claimed on another class (0x00426e18), with an int result.
// FUNCTION: STARFLEETOP 0x005fc4d3
void tMetaClientChatPanel::fn_005fc4d3( c_0046aa10_message msg )
{
	tOptex::tGuard guard( &field_b8 );

	if( field_e0 )
	{
		switch( msg.id )
		{
		case 0x10c01:
			field_dc = 1;
			fn_slot19();
			fn_slot18();
			break;
		case 0x10c02:
			field_dc = 0;
			fn_slot19();
			fn_slot18();
			break;
		case 0x100:
			if( msg.m_04 == 0x102&& reinterpret_cast< fn_005fc4d3_field_e0* >( field_e0 )->vfunction22()
				&& reinterpret_cast< fn_005fc4d3_field_e0* >( field_e0 )->vfunction10() )
			{
				if( ( (fn_00426988_Class*) this )->fn_00426e18() )
				{
					( (tMetaClientChatCtlrC*) ( (fn_00426988_Class*) this )->fn_00426e18() )->fn_005f9569( std::string( ( (tString*) field_e0->vfunction23() )->mCharStr( 0 ) ) );
				}
				field_e0->vfunction24( tString( "" ) );
			}
			break;
		}
	}

	guard.Leave();
}

// MATCH-ONLY: the compiler's destructor, inline as in unsorted/fn_005F745F.cpp.
inline fn_0055fe12_value::~fn_0055fe12_value()
{
}

fn_005f745f_object* fn_005f72ab();

// MATCH-ONLY: the getters are folded bodies; the casts name each by its one symbol.
// FUNCTION: STARFLEETOP 0x005fc618
void tMetaClientChatPanel::fn_slot15( void )
{
	while( !fn_005f72ab()->FUN_005f76f8() )
	{
		fn_0055fe12_value value = fn_005f72ab()->FUN_005f75a3();
		fn_005fc6e1( *(const std::string*) ( (fn_005cf073_owner&) value ).fn_005cf073(), *(const int*) &( (tMetaClientMapQueue&) value ).fn_0058c2e1() );
	}

	while( !fn_005f72ab()->FUN_005f771b() )
	{
		fn_005f7a4b_value value = fn_005f72ab()->FUN_005f767d();
		switch( *(const int*) ( (fn_005cf073_owner&) value ).fn_005cf073() )
		{
		case 0:
			if( ( (fn_00426988_Class*) this )->fn_00426e18() )
			{
				( (tMetaClientChatCtlrC*) ( (fn_00426988_Class*) this )->fn_00426e18() )->fn_005fa649( false );
			}
			break;
		case 1:
			if( ( (fn_00426988_Class*) this )->fn_00426e18() )
			{
				( (tMetaClientChatCtlrC*) ( (fn_00426988_Class*) this )->fn_00426e18() )->fn_005fa649( true );
			}
			break;
		}
	}
}
