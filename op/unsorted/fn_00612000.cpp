// Unit:      unsorted/fn_00612000.cpp
// Functions: 0x0061233e to 0x00612e70, 30 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>
#include <vector>
#include <exception>
#include <stdarg.h>
#include <stdio.h>
#include "unsorted/Integer.h"
#include "unsorted/fn_0060f640_str.h"

// The element copy construction 0x00613d40 (the library's _Construct).
namespace std
{
template<> void _Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V );
};

// HYPOTHESIS: the library vector's _Ucopy(first, last, dest) for CryptoPP::Integer, as for
// 0x006791d0; written as a member of a placeholder class.
struct fn_00612b10_vector
{
	CryptoPP::Integer* fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest );
};

// HYPOTHESIS: the same helper for a 0x10-byte element copied by 0x00613d90; its type is unknown.
struct fn_00612b50_vector
{
	struct entry
	{
		char	m_pad[0x10];
	};

	entry* fn_00612b50( entry* first, entry* last, entry* dest );
};

// HYPOTHESIS: the same helper for a 0xc-byte element copied by 0x00613e50; its type is unknown.
struct fn_00612be0_vector
{
	struct entry
	{
		char	m_pad[0xc];
	};

	entry* fn_00612be0( entry* first, entry* last, entry* dest );
};

// HYPOTHESIS: the owner of a vector of 0xc-byte elements at its start; only its capacity is read.
class fn_00612b90_Owner
{
public:
	int fn_00612b90();

	std::vector<fn_00612be0_vector::entry> field_0;
};

void fn_00613d90( fn_00612b50_vector::entry* dest, fn_00612b50_vector::entry* src );
void fn_00613e50( fn_00612be0_vector::entry* dest, fn_00612be0_vector::entry* src );

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA( const char* pText );

extern char g_00c3ac98[];	// the message buffer
extern fn_0060f640_str g_00c3b468;	// the log file's name; empty for the debugger

// HYPOTHESIS: formats as printf does, then appends to the log file or writes to the debugger.
// The callers declare one parameter.
// FUNCTION: STARFLEETOP 0x006123b0
void fn_006123b0( const char* pText )
{
	va_list args;
	va_start( args, pText );
	vsprintf( g_00c3ac98, pText, args );
	if ( g_00c3b468.fn_0060f6e0() )
	{
		FILE* file = fopen( g_00c3b468.fn_0060f6d0(), "a+" );
		fprintf( file, g_00c3ac98 );
		fclose( file );
	}
	else
	{
		OutputDebugStringA( g_00c3ac98 );
		OutputDebugStringA( "\n" );
	}
}

// HYPOTHESIS: a DirectPlay COM interface; slot 50 fits IDirectPlay4::GetMessageQueue
// (from, to, flags, messages, bytes), with 1 for the send queue and 2 for the receive queue.
class fn_00612420_DirectPlayObject
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual long __stdcall GetMessageQueue( int from, int to, unsigned long flags, unsigned long* pMessages, unsigned long* pBytes );
};

// HYPOTHESIS: the class holding the DirectPlay object at +0x44, as
// fn_00616000_DirectPlayHolder does; 0x00617960 takes the call's result.
class fn_00612420_owner
{
public:
	void fn_00612420( unsigned long* pMessages, unsigned long* pBytes );
	void fn_006124c0( unsigned long* pMessages, unsigned long* pBytes );
	void fn_00617960( long hr );

	char	pad00[0x44];
	fn_00612420_DirectPlayObject*	m44;
};

// HYPOTHESIS: the instructions match as far as they go; the symbol table ends this function at
// 0x00612493, inside the catch block, and the rest of the body runs on to 0x006124bb.
// FUNCTION: STARFLEETOP 0x00612420
void fn_00612420_owner::fn_00612420( unsigned long* pMessages, unsigned long* pBytes )
{
	long hr;
	*pMessages = 0;
	*pBytes = 0;
	try
	{
		if ( m44 )
			hr = m44->GetMessageQueue( 0, 0, 1, pMessages, pBytes );
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
	}
	fn_00617960( hr );
}

// HYPOTHESIS: as 0x00612420; the table ends this one at 0x00612533 and it runs on to 0x0061255b.
// FUNCTION: STARFLEETOP 0x006124c0
void fn_00612420_owner::fn_006124c0( unsigned long* pMessages, unsigned long* pBytes )
{
	long hr;
	*pMessages = 0;
	*pBytes = 0;
	try
	{
		if ( m44 )
			hr = m44->GetMessageQueue( 0, 0, 2, pMessages, pBytes );
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
	}
	fn_00617960( hr );
}

// HYPOTHESIS: a class with a virtual destructor and two of the short strings; its name and other
// members are not recovered.
class fn_00612a20_class
{
public:
	virtual ~fn_00612a20_class();

	char			m04[0x10 - 0x04];
	fn_0060f640_str	m10;
	char			m1c[0x40 - 0x1c];
	fn_0060f640_str	m40;
};

// FUNCTION: STARFLEETOP 0x00612a20
fn_00612a20_class::~fn_00612a20_class()
{
}

// FUNCTION: STARFLEETOP 0x00612b10
CryptoPP::Integer* fn_00612b10_vector::fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest )
{
	for( ; first != last; ++first, ++dest )
		std::_Construct( dest, *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b50
fn_00612b50_vector::entry* fn_00612b50_vector::fn_00612b50( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613d90( dest, first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00612b90
int fn_00612b90_Owner::fn_00612b90()
{
	return field_0.capacity();
}

// FUNCTION: STARFLEETOP 0x00612be0
fn_00612be0_vector::entry* fn_00612be0_vector::fn_00612be0( entry* first, entry* last, entry* dest )
{
	for( ; first != last; ++first, ++dest )
		fn_00613e50( dest, first );
	return dest;
}
