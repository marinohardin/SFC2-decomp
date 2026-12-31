// Unit:      unsorted/fn_004013F0.cpp
// Functions: 0x004013f0 to 0x0040147b, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define DIRECTINPUT_VERSION 0x0700
#include <windows.h>
#include <dinput.h>

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004013e4
void fn_004013e4()
{
	atexit( fn_004bd431 );
}

// Stand-in: the keyboard's DirectInput object and device (original name unknown).
class fn_004013f0_owner
{
public:
	void fn_004013f0( HWND window );
	void fn_0040147b();

	IDirectInputA *field_0;
	IDirectInputDeviceA *field_4;
};

// FUNCTION: STARFLEETOP 0x004013f0
void fn_004013f0_owner::fn_004013f0( HWND window )
{
	// The release of fn_0040147b, written out: it follows this function and is not inlined here.
	if( field_4 )
	{
		field_4->Unacquire();
		field_4->Release();
		field_4 = NULL;
	}
	if( field_0 )
	{
		field_0->Release();
		field_0 = NULL;
	}

	if( FAILED( DirectInputCreateA( GetModuleHandleA( NULL ), DIRECTINPUT_VERSION, &field_0, NULL ) ) )
		return;
	if( FAILED( field_0->CreateDevice( GUID_SysKeyboard, &field_4, NULL ) ) )
		return;
	if( FAILED( field_4->SetDataFormat( &c_dfDIKeyboard ) ) )
		return;
	if( FAILED( field_4->SetCooperativeLevel( window, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | 0x10 ) ) )		// 0x10 is DISCL_NOWINKEY, newer than this header
		return;
	field_4->Acquire();
}

// FUNCTION: STARFLEETOP 0x0040147b
void fn_004013f0_owner::fn_0040147b()
{
	if( field_4 )
	{
		field_4->Unacquire();
		field_4->Release();
		field_4 = NULL;
	}
	if( field_0 )
	{
		field_0->Release();
		field_0 = NULL;
	}
}
