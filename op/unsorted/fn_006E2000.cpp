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
