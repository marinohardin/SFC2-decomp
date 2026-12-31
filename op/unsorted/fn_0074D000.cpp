// Unit:      unsorted/fn_0074D000.cpp
// Functions: 0x0074d056 to 0x0074d69f, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <xlocinfo.h>

extern unsigned int g_00c7ffec;
extern unsigned long g_00c7ffdc;
extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);
int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int size, char* dest, int capacity, int page, int check);

// HYPOTHESIS: the caller already holds the locale lock. The high byte
// starts a double-byte character only when its classification has bit 15.
// FUNCTION: STARFLEETOP 0x0074d056
int fn_0074d056(int value, const _Ctypevec* locale)
{
	unsigned long handle;
	unsigned int page;
	if (!locale)
	{
		handle = g_00c7ffdc;
		page = g_00c7ffec;
	}
	else
	{
		handle = locale->_Hand;
		page = locale->_Page;
	}
	if (!handle)
	{
		if (value >= 'a' && value <= 'z')
			value -= 'a' - 'A';
		return value;
	}
	if (value < 256 && !(g_0088eddc > 1 ? _isctype(value, 2) : g_0088ebd0[value] & 2))
		return value;
	char input[3];
	unsigned char output[3];
	int size;
	if (g_0088ebd0[(unsigned char)(value >> 8)] & 0x8000)
	{
		input[0] = (char)(value >> 8);
		input[1] = (char)value;
		input[2] = 0;
		size = 2;
	}
	else
	{
		input[0] = (char)value;
		input[1] = 0;
		size = 1;
	}
	int n = fn_0073ebbb(handle, 0x200, input, size, (char*)output, 3, page, 1);
	if (!n)
		return value;
	else
		return n == 1 ? output[0] : ((output[1] << 8) | output[0]);
}

double fn_0075a7c4(const char* text, char** end);

// FUNCTION: STARFLEETOP 0x0074d137
extern "C" double __cdecl _Stod(const char* text, char** end, long power)
{
	double value = fn_0075a7c4(text, end);
	while (power > 0)
	{
		value *= 10.0;
		--power;
	}
	while (power < 0)
	{
		value *= 0.1;
		++power;
	}
	return value;
}

extern "C" double __cdecl _Stod(const char*, char**, long);

// The float overload at 0x004055d4 calls _Stof and stores the x87 result.
// FUNCTION: STARFLEETOP 0x0074d173
extern "C" float __cdecl _Stof(const char* text, char** end, long power)
{
	return (float)_Stod(text, end, power);
}

#include <windows.h>

extern long g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
int fn_0074d1e7(char* out, unsigned short wc, mbstate_t* state, const _Cvtvec* locale);

// HYPOTHESIS: the conversion is stateless. Both 0x0074d188 and 0x0074d25a use lock 19.
// FUNCTION: STARFLEETOP 0x0074d188
int fn_0074d188(char* out, unsigned short wc, mbstate_t*, const _Cvtvec* locale)
{
	InterlockedIncrement(&g_00c81d4c);
	int locked = 0;
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	int result = fn_0074d1e7(out, wc, 0, locale);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return result;
}

#include <errno.h>

// HYPOTHESIS: the C locale maps single bytes directly. Reject a substituted character.
// FUNCTION: STARFLEETOP 0x0074d1e7
int fn_0074d1e7(char* out, unsigned short wc, mbstate_t*, const _Cvtvec* locale)
{
	unsigned long handle;
	unsigned int page;
	if (!locale)
	{
		handle = g_00c7ffdc;
		page = g_00c7ffec;
	}
	else
	{
		handle = locale->_Hand;
		page = locale->_Page;
	}
	if (!handle)
	{
		if (wc <= 255)
		{
			*out = (char)wc;
			return 1;
		}
	}
	else
	{
		BOOL substituted = FALSE;
		int result = WideCharToMultiByte(page, 0x220, &wc, 1, out, g_0088eddc, 0, &substituted);
		if (result && !substituted)
			return result;
	}
	errno = EILSEQ;
	return -1;
}

// HYPOTHESIS: use the locale lock only when the fast reader count cannot protect the snapshot.
// FUNCTION: STARFLEETOP 0x0074d25a
extern "C" _Cvtvec __cdecl _Getcvt()
{
	InterlockedIncrement(&g_00c81d4c);
	int locked = 0;
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	_Cvtvec result;
	result._Hand = g_00c7ffdc;
	result._Page = g_00c7ffec;
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return result;
}

#include <limits.h>

// HYPOTHESIS: 0x0074d188 writes a multibyte character. Only a single byte is accepted.
// FUNCTION: STARFLEETOP 0x0074d2ae
int fn_0074d2ae(unsigned short wc)
{
	char bytes[MB_LEN_MAX];
	if (wc == 0xffff || fn_0074d188(bytes, wc, 0, 0) != 1)
		return -1;
	return bytes[0];
}

#include <fstream>
#include <new>
#include <stdio.h>

extern std::filebuf g_00c804b0;
extern std::filebuf g_00c80388;
extern std::filebuf g_00c80418;
extern std::istream g_00c80470;
extern std::ostream g_00c803e0;
extern std::ostream g_00c80508;
extern std::ostream g_00c80350;

// HYPOTHESIS: the standard stream objects, built uninitialized and set up later by Init.
// FUNCTION: STARFLEETOP 0x0074d2f3
// FUNCTION: STARFLEETOP 0x0074d2e6
std::filebuf g_00c804b0 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d320
// FUNCTION: STARFLEETOP 0x0074d313
std::filebuf g_00c80388 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d34f
// FUNCTION: STARFLEETOP 0x0074d340
std::istream g_00c80470 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d37e
// FUNCTION: STARFLEETOP 0x0074d36f
std::ostream g_00c803e0 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d3ab
// FUNCTION: STARFLEETOP 0x0074d39e
std::filebuf g_00c80418 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d3da
// FUNCTION: STARFLEETOP 0x0074d3cb
std::ostream g_00c80508 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d409
// FUNCTION: STARFLEETOP 0x0074d3fa
std::ostream g_00c80350 = std::_Noinit;

// HYPOTHESIS: initialize the standard streams once. The two error
// streams share the buffer built over stderr. Only one sets unitbuf.
// FUNCTION: STARFLEETOP 0x0074d41f
std::ios_base::Init::Init()
{
	bool first;
	{
		std::_Lockit lock;
		if (_Init_cnt >= 0)
		{
			++_Init_cnt;
			first = false;
		}
		else
		{
			_Init_cnt = 1;
			first = true;
		}
	}
	if (first)
	{
		new (&g_00c804b0) std::filebuf(stdin);
		new (&g_00c80388) std::filebuf(stdout);
		new (&g_00c80470) std::istream(&g_00c804b0, true);
		new (&g_00c803e0) std::ostream(&g_00c80388, true, true);
		g_00c80470.tie(&g_00c803e0);
		new (&g_00c80418) std::filebuf(stderr);
		new (&g_00c80508) std::ostream(&g_00c80418, true, true);
		g_00c80508.tie(&g_00c803e0);
		g_00c80508.setf(std::ios_base::unitbuf);
		new (&g_00c80350) std::ostream(&g_00c80418, true, true);
		g_00c80350.tie(&g_00c803e0);
	}
}

#include <ostream>

// HYPOTHESIS: the last Init instance flushes the three standard output streams.
// Keep their addresses until each stream's identity is confirmed.
// FUNCTION: STARFLEETOP 0x0074d59e
std::ios_base::Init::~Init()
{
	bool last;
	{
		std::_Lockit lock;
		last = --_Init_cnt == 0;
	}
	if (last)
	{
		g_00c803e0.flush();
		g_00c80508.flush();
		g_00c80350.flush();
	}
}

// HYPOTHESIS: 0x0074d36f constructs an uninitialized output stream with a virtual ios base.
// FUNCTION: STARFLEETOP 0x0074d5e1
template<> std::basic_ostream<char, std::char_traits<char> >::basic_ostream(std::_Uninitialized)
{
	_Addstd();
}

#include <istream>

// HYPOTHESIS: the extra word before the virtual ios base holds the input character count.
// FUNCTION: STARFLEETOP 0x0074d640
template<> std::basic_istream<char, std::char_traits<char> >::basic_istream(std::_Uninitialized)
{
	_Addstd();
}

// MATCH-ONLY: never called. Emit the two uninitialized constructors
// without instantiating every member of the two stream classes.
void fn_0074d5e1_use(void* storage, std::_Uninitialized tag)
{
	new (storage) std::ostream(tag);
}

void fn_0074d640_use(void* storage, std::_Uninitialized tag)
{
	new (storage) std::istream(tag);
}
