// Unit:      unsorted/fn_006E2000.cpp
// Functions: 0x006e2190 to 0x006e2e90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#include <windows.h>
#include <string>
#include "unsorted/fn_006ee3d0_result.h"
#include "unsorted/fn_006e1db0_object.h"
#include "unsorted/fn_006e0520_owner.h"

// 0x006e24f0; the name is the SDK library's.
wchar_t* AsciiToWide( wchar_t* dest, const char* src, unsigned int length );

// HYPOTHESIS: the two halves of the reference count and the assignment; inline, 0x006e2190
// expands them.
inline fn_0046de63_object *fn_006e2190_addref(fn_0046de63_object *object)
{
    ::InterlockedIncrement(&object->m04);
    return object;
}

inline void fn_006e2190_release(fn_0046de63_object *object)
{
    if (::InterlockedDecrement(&object->m04) <= 0)
        delete reinterpret_cast<fn_0046de63_Object *>(object);
}

inline fn_006ee3d0_result &fn_006ee3d0_result::operator=(fn_0046de63_object *p)
{
    if (m00 != p)
    {
        if (m00)
            fn_006e2190_release(m00);
        m00 = p ? fn_006e2190_addref(p) : 0;
    }
    return *this;
}

// FUNCTION: STARFLEETOP 0x006e2190
long fn_006e1db0_object::fn_006e2190(const std::string &name, fn_006ee3d0_result *out)
{
    if (!m08)
        return 1;
    unsigned long size = 0;
    long type = fn_006e1eb0(name, &size);
    long result;
    if (type != REG_NONE)
    {
        if (type != REG_BINARY)
            result = 2;
        else
        {
            unsigned long length = size;
            if (length != 0)
            {
                *out = new fn_0046de63_object(m1c, length, 0);
                result = 0;
            }
            else
                result = 4;
        }
    }
    else
        result = 1;
    return result;
}

// FUNCTION: STARFLEETOP 0x006e22f0
bool fn_006e1db0_object::fn_006e22f0(const std::string &name, long data, long size)
{
    if (!m08)
        return 0;
    if (::RegSetValueExA(m04, name.c_str(), 0, REG_BINARY, (const BYTE *)data, size)
        != ERROR_SUCCESS)
        return false;
    return true;
}

// MATCH-ONLY: the library header's npos, given its value before 0x006e23c0 uses it: the original
// has the constant -1 there, and VC6 otherwise reads npos from memory. selectany keeps it the
// shared copy the template would give.
template<> __declspec( selectany ) const std::wstring::size_type std::wstring::npos = -1;

// HYPOTHESIS: only registers differ. In the destructor of result, expanded at the end, the original
// holds the buffer in eax and its count in cl; this holds them in ecx and al.
// FUNCTION: STARFLEETOP 0x006e23c0
std::wstring fn_006e23c0( const std::string& text )
{
	unsigned int length = text.length();
	if ( length == 0 )
		return std::wstring();
	wchar_t* buffer = new wchar_t[length + 1];
	AsciiToWide( buffer, text.c_str(), length );
	buffer[length] = 0;
	std::wstring result( buffer );
	delete[] buffer;
	return result;
}

// FUNCTION: STARFLEETOP 0x006e24f0
wchar_t* AsciiToWide( wchar_t* dest, const char* src, unsigned int length )
{
	if ( !dest )
		return 0;
	*dest = 0;
	if ( src )
		::MultiByteToWideChar( CP_ACP, 0, src, length, dest, length );
	return dest;
}

// HYPOTHESIS: a 0x8c-byte object with its own thread: 0x006e27b0 constructs it, the thread
// handle is at +0x0c, its id at +0x10 and the byte at +0x14 is set while no thread is to run.
// The names of the virtual functions are not known.
class fn_006e27b0_object
{
public:
	fn_006e27b0_object();
	virtual void fn_vfunction0();
	virtual void fn_vfunction1( int flags );
	virtual void fn_vfunction2();
	void fn_006e2bd0( fn_006e0520_owner* owner, DWORD time );

	// HYPOTHESIS: inline start and stop; their names are not known.
	void fn_start();
	void fn_stop();

	char pad04[0x08];
	unsigned long m0c;
	DWORD m10;
	bool m14;
	char pad15[0x77];
};

void __cdecl fn_006d1310( void* param );
// MATCH-ONLY: C linkage, as a C library function: 0x006e2670 keeps no unwind state for the call.
extern "C" unsigned long __cdecl fn_0073a7ea( void (__cdecl* start)( void* ), unsigned int stack, void* param );

extern fn_006e27b0_object* g_00c7ef5c;

inline void fn_006e27b0_object::fn_start()
{
	if ( m14 )
	{
		m14 = false;
		m0c = fn_0073a7ea( fn_006d1310, 0, this );
	}
}

inline void fn_006e27b0_object::fn_stop()
{
	if ( !m14 )
	{
		m14 = true;
		fn_vfunction2();
		if ( ::GetCurrentThreadId() != m10 )
			::WaitForSingleObject( (HANDLE)m0c, INFINITE );
	}
}

// FUNCTION: STARFLEETOP 0x006e2670
void fn_006e2670( bool start )
{
	fn_006e27b0_object* object = new fn_006e27b0_object;
	g_00c7ef5c = object;
	if ( start )
		object->fn_start();
}

// FUNCTION: STARFLEETOP 0x006e26f0
void fn_006e26f0()
{
	fn_006e27b0_object* object = g_00c7ef5c;
	g_00c7ef5c = 0;
	object->fn_stop();
	object->fn_vfunction1( 1 );
}

// FUNCTION: STARFLEETOP 0x006e2760
void fn_006e2760( fn_006e0520_owner* owner, DWORD time )
{
	if ( g_00c7ef5c )
	{
		g_00c7ef5c->fn_006e2bd0( owner, time );
		return;
	}
	owner->fn_006e0520();
}
