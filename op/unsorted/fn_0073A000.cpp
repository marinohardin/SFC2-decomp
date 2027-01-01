// Unit:      unsorted/fn_0073A000.cpp
// Functions: 0x0073a032 to 0x0073af90, 44 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <ctype.h>
#include <excpt.h>
#include <limits.h>
#include <mbstring.h>
#include <process.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// The compiler's <typeinfo.h> declaration, repeated here so the manifest can see the class.
class type_info
{
public:
	virtual ~type_info();
	const char* name() const;
private:
	void* _m_data;
	char _m_d_name[1];
};

long fn_0073aaa1( tm* value, int local );

void fn_00736d7c();
void fn_007460c5();
extern unsigned char g_00c7ffb0;

extern int g_00c7fed4;
void fn_00745df0();
void fn_00745e29( int error );

void fn_0073b130( int lock );

void fn_0073b191( int lock );

void fn_0073a9ef( FILE* stream );
void fn_0073aa41( FILE* stream );
int fn_0073cb5b( FILE* stream, const char* format, va_list args );

// The two thread start routines use different calling conventions for the
// entry at +0x48. Both creators allocate 0x74 bytes.
struct fn_0073c023_Data
{
	DWORD field_00;
	HANDLE field_04;
	char field_08[0x10];
	unsigned char* field_18;
	char field_1c[0x24];
	tm* field_40;
	char field_44[4];
	union
	{
		void (__cdecl *field_48)( void* );
		unsigned (__stdcall *field_48ex)( void* );
	};
	void* field_4c;
	char field_50[0x24];
};

fn_0073c023_Data* fn_0073c023();
void fn_0073c08a( fn_0073c023_Data* data );
extern "C" void __cdecl _amsg_exit( int code );
extern void (__cdecl *g_0088e908)();

extern unsigned __int64 g_00c7fed8;

void fn_007376e6( unsigned long error );

int fn_0073d60c( FILE* stream, const char* format, va_list args );
int fn_0073c1e1( int ch, FILE* stream );

fn_0073c023_Data* fn_0072ef40( unsigned int count, unsigned int size );
void fn_0073c010( fn_0073c023_Data* data );
DWORD __stdcall fn_0073aebd( void* parameter );

extern int g_00c81b3c;
extern unsigned char g_00c81c41[];

extern DWORD g_0088f150;
extern void (__cdecl *g_0088e904)();
int fn_00745616( unsigned long code, EXCEPTION_POINTERS* info );
__declspec(noreturn) void fn_0073b683( int code );
void fn_0073a8f4();

extern unsigned short* g_0088ebd0;
int fn_00745f7c( unsigned long kind, const char* bytes, int count, unsigned short* out,
	int codePage, int locale, int strict );

DWORD __stdcall fn_0073a861( void* parameter );

void fn_0073af59( unsigned int code );

extern unsigned int g_00c7ff88;
extern unsigned int g_00c7ff84;
extern unsigned int g_00c7ff80;
extern unsigned int g_00c7ff7c;
extern char* g_00c82d84;
extern char* g_00c7fecc;
int fn_00745d93( int mode );
void fn_0073a3cd( int error );
int fn_0073bfbc();
void fn_00740ba8();
char* fn_00745aec();
void fn_0074589f();
void fn_007457e6();
void fn_0073b645();
char* fn_0074578e();
int WINAPI fn_0069a840( HINSTANCE instance, HINSTANCE previous, char* commandLine, int show );
__declspec(noreturn) void fn_0073b672( int code );

extern tm g_00c7fee8;
extern int g_0088f7b8[];
extern int g_0088f7ec[];

extern unsigned long g_00c7ffdc;
extern int g_00c81d48;
extern long g_00c81d4c;
int fn_0073ebbb( unsigned long locale, unsigned long flags, const char* src, int count,
	char* dst, int capacity, int page, int strict );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

extern long g_0088f5e4;
extern long g_0088f5ec;
void fn_00740d64();
tm* fn_0073ad48( const long* value );

char* fn_00741418( char* output, const char* name, int length,
	void* (__cdecl *allocate)( size_t ), void (__cdecl *release)( void* ), unsigned short flags );

// FUNCTION: STARFLEETOP 0x0073a032
const char* type_info::name() const
{
	if ( !_m_data )
	{
		char* text = fn_00741418( 0, &_m_d_name[1], 0, malloc, ::operator delete, 0x2800 );
		for ( size_t last = strlen( text ) - 1; text[last] == ' '; --last )
			text[last] = 0;
		fn_0073b130( 27 );
		strcpy( (char*)( ((type_info*)this)->_m_data = malloc( strlen( text ) + 1 ) ), text );
		::operator delete( text );
		fn_0073b191( 27 );
	}
	return (const char*)_m_data;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives the remainder of a division of two 64-bit whole numbers, both with a sign.
// In: a, then b, each a 64-bit number in two halves on the stack, the lower half first. The
//   function takes them off the stack itself, unlike a normal C function.
// Out: edx:eax is the remainder, with the sign of a (eax the lower half).
// Changes: ecx and the flags.
// Uses: x86.
// Replace with: nothing by hand: the C++ code says a % b. The compiler calls this function
//   because this processor's registers hold 32 bits; a port's compiler does it in its own
//   way.
// Evidence: the compiler library's own symbol, __allrem: the code of llrem.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073a0b0
void _allrem()
{
	__asm
	{
		push ebx
		push edi
		// edi is 1 if a is negative. Make a positive. Its halves are at 0x0c and 0x10 above
		// the stack pointer, those of b at 0x14 and 0x18.
		xor edi, edi
		mov eax, dword ptr [esp + 0x10]
		or eax, eax
		jge aDone
		inc edi
		mov edx, dword ptr [esp + 0xc]
		neg eax
		neg edx
		sbb eax, 0
		mov dword ptr [esp + 0x10], eax
		mov dword ptr [esp + 0xc], edx
	aDone:
		// Make b positive; its sign does not matter.
		mov eax, dword ptr [esp + 0x18]
		or eax, eax
		jge bDone
		mov edx, dword ptr [esp + 0x14]
		neg eax
		neg edx
		sbb eax, 0
		mov dword ptr [esp + 0x18], eax
		mov dword ptr [esp + 0x14], edx
	bDone:
		// Does b fit 32 bits? Then divide in two steps, and keep what is left.
		or eax, eax
		jne large
		mov ecx, dword ptr [esp + 0x14]
		mov eax, dword ptr [esp + 0x10]
		xor edx, edx
		div ecx
		mov eax, dword ptr [esp + 0xc]
		div ecx
		mov eax, edx
		xor edx, edx
		dec edi
		jns negate
		jmp done
	large:
		// b has more than 32 bits. Halve both numbers until it has not, and divide: that gives
		// the answer or one too many.
		mov ebx, eax
		mov ecx, dword ptr [esp + 0x14]
		mov edx, dword ptr [esp + 0x10]
		mov eax, dword ptr [esp + 0xc]
	halve:
		shr ebx, 1
		rcr ecx, 1
		shr edx, 1
		rcr eax, 1
		or ebx, ebx
		jne halve
		div ecx
		// Multiply back and compare with a; if it is larger, take b off once.
		mov ecx, eax
		mul dword ptr [esp + 0x18]
		xchg ecx, eax
		mul dword ptr [esp + 0x14]
		add edx, ecx
		jb oneLess
		cmp edx, dword ptr [esp + 0x10]
		ja oneLess
		jb remainder
		cmp eax, dword ptr [esp + 0xc]
		jbe remainder
	oneLess:
		sub eax, dword ptr [esp + 0x14]
		sbb edx, dword ptr [esp + 0x18]
	remainder:
		// The remainder, with its sign changed: a less the product.
		sub eax, dword ptr [esp + 0xc]
		sbb edx, dword ptr [esp + 0x10]
		dec edi
		jns done
	negate:
		// The remainder has the sign of a.
		neg edx
		neg eax
		sbb edx, 0
	done:
		pop edi
		pop ebx
		ret 0x10
	}
}

// The compiler's runtime library, floating-point mathematics. Its shared helpers are in
// unsorted/fn_0073E000.cpp and unsorted/fn_00740000.cpp.
extern "C" void _checkTOS_withFB();
extern "C" void _fload_withFB();		// 0x0073e0b5
extern "C" void _convertTOStoQNaN();
extern "C" void _fast_exit();
extern "C" void _math_exit();			// 0x0073e11b
extern "C" void _startOneArgErrorHandling();	// 0x0073e217
extern "C" int __fastflag;			// 0x00c7fea4, not 0: skip the checks of results
extern "C" unsigned short _DEFAULT_CW_in_mem;	// 0x007bbec8, the usual x87 settings
extern "C" char _pi_by_2_to_61[10];		// 0x007bbeca, a large multiple of pi, 10-byte float
extern "C" char _indefinite[10];		// 0x0088f170, "not a number", 10-byte float
extern "C" char _minfinity[10];			// 0x0088f51a, minus infinity, 10-byte float
extern "C" double __cdecl log10(double x);
extern char g_0088ebb0[];			// "log10"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the logarithm to base 10 of a number the caller already holds in a
//   floating-point register: x.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for log10() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into log10, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIlog10: the code of log10.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073a170
void __cdecl _CIlog10()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter log10 after its own two instructions, which load x: here it is loaded.
		call log10 + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the logarithm to base 10 of x.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: log10 from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _log10: the code of log10.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073a184
double __cdecl log10(double x)
{
	__asm
	{
		// Load x. The flags say whether it is an infinity or not a number.
		lea edx, [esp + 4]
		call _fload_withFB
		// Keep the floating-point settings on the stack.
		push edx
		fstcw word ptr [esp]
		je special
		// eax = the upper half of x: sign, exponent and the first bits of the fraction.
		mov eax, dword ptr [esp + 0xc]
		// If the floating-point settings are not the usual ones, load the usual ones (round to
		// nearest, no traps) for this function. The old ones stay on the stack.
		cmp word ptr [esp], 0x27f
		je masked
		fldcw word ptr [_DEFAULT_CW_in_mem]
	masked:
		// Zero (or nearly so) and negative numbers go their own way.
		test eax, 0x7ff00000
		je tiny
		test eax, 0x80000000
		jne invalid
	compute:
		// log10(2) * log2(x).
		fldlg2
		fxch st(1)
		fyl2x
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		lea ecx, [g_0088ebb0]
		mov edx, 0x1b
		jmp _math_exit
	special:
		// x is an infinity or not a number: which of the two?
		test eax, 0xfffff
		jne notANumber
		cmp dword ptr [esp + 8], 0
		jne notANumber
		// The logarithm of plus infinity is itself.
		and eax, 0x80000000
		je leaving
	invalid:
		// Negative: no logarithm. The result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
		jmp failed
	notANumber:
		// Not a number: the result is x again, and eax says which kind.
		call _convertTOStoQNaN
		jmp failed
	tiny:
		// The exponent is zero. If x is only nearly zero, the ordinary way still works.
		test eax, 0xfffff
		jne compute
		cmp dword ptr [esp + 8], 0
		jne compute
		// The logarithm of zero is minus infinity, error 2.
		fstp st(0)
		fld tbyte ptr [_minfinity]
		mov eax, 2
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		lea ecx, [g_0088ebb0]
		mov edx, 0x1b
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Shifts a 64-bit whole number with a sign to the right.
// In: edx:eax is the number (eax the lower half); cl is the number of places.
// Out: edx:eax is the result. The places that become free get the sign.
// Changes: cl and the flags.
// Uses: x86.
// Replace with: nothing by hand: the C++ code says a >> n. The compiler calls this function
//   because this processor's registers hold 32 bits; a port's compiler does it in its own
//   way.
// Evidence: the compiler library's own symbol, __allshr: the code of llshr.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073a240
void _allshr()
{
	__asm
	{
		// 64 or more: only the sign is left.
		cmp cl, 0x40
		jae all
		cmp cl, 0x20
		jae by32
		// Fewer than 32.
		shrd eax, edx, cl
		sar edx, cl
		ret
	by32:
		// 32 to 63: the lower half comes from the upper one.
		mov eax, edx
		sar edx, 0x1f
		and cl, 0x1f
		sar eax, cl
		ret
	all:
		sar edx, 0x1f
		mov eax, edx
		ret
	}
}



// FUNCTION: STARFLEETOP 0x0073a261
int fn_0073a261( const char* name, int mode )
{
	DWORD attributes = GetFileAttributesA( name );
	if ( attributes == (DWORD)-1 )
		goto failed;
	if ( mode & 0x80 )
		attributes &= ~FILE_ATTRIBUTE_READONLY;
	else
		attributes |= FILE_ATTRIBUTE_READONLY;
	if ( !SetFileAttributesA( name, attributes ) )
	{
failed:
		fn_007376e6( GetLastError() );
		return -1;
	}
	return 0;
}

// HYPOTHESIS: not exact because the analysis counts the __except handler (from 0x0073a39d) apart
// and so ends the function at the filter's return; every instruction before that agrees.
// FUNCTION: STARFLEETOP 0x0073a2a0
void fn_0073a2a0()
{
	STARTUPINFOA info;

	g_00c7ff7c = GetVersion();
	g_00c7ff88 = ( g_00c7ff7c >> 8 ) & 0xff;
	g_00c7ff84 = g_00c7ff7c & 0xff;
	g_00c7ff80 = ( g_00c7ff84 << 8 ) + g_00c7ff88;
	g_00c7ff7c = g_00c7ff7c >> 16;
	if ( !fn_00745d93( 1 ) )
		fn_0073a3cd( 28 );
	if ( !fn_0073bfbc() )
		fn_0073a3cd( 16 );

	__try
	{
		fn_00740ba8();
		g_00c82d84 = GetCommandLineA();
		g_00c7fecc = fn_00745aec();
		fn_0074589f();
		fn_007457e6();
		fn_0073b645();
		info.dwFlags = 0;
		GetStartupInfoA( &info );
		char* commandLine = fn_0074578e();
		int result = fn_0069a840( GetModuleHandleA( 0 ), 0, commandLine,
			info.dwFlags & STARTF_USESHOWWINDOW ? info.wShowWindow : SW_SHOWDEFAULT );
		fn_0073b672( result );
	}
	__except ( fn_00745616( GetExceptionCode(), GetExceptionInformation() ) )
	{
		fn_0073b683( GetExceptionCode() );
	}
}

extern void (__cdecl *g_0088ebc0)( int code );

// FUNCTION: STARFLEETOP 0x0073a3a8
extern "C" void __cdecl _amsg_exit( int code )
{
	if ( g_00c7fed4 == 1 )
		fn_00745df0();
	fn_00745e29( code );
	g_0088ebc0( 255 );
}

// FUNCTION: STARFLEETOP 0x0073a3cd
void fn_0073a3cd( int error )
{
	if ( g_00c7fed4 == 1 )
		fn_00745df0();
	fn_00745e29( error );
	ExitProcess( 255 );
}

// FUNCTION: STARFLEETOP 0x0073a3f1
int __cdecl vsprintf( char* buffer, const char* format, va_list args )
{
	FILE stream;
	stream._ptr = stream._base = buffer;
	stream._flag = _IOSTRG | _IOWRT;
	stream._cnt = INT_MAX;
	int result = fn_0073d60c( &stream, format, args );
	if ( --stream._cnt >= 0 )
		*stream._ptr++ = 0;
	else
		fn_0073c1e1( 0, &stream );
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies two 64-bit whole numbers, with or without a sign, and keeps the lower 64
//   bits.
// In: a, then b, each a 64-bit number in two halves on the stack, the lower half first. The
//   function takes them off the stack itself, unlike a normal C function.
// Out: edx:eax is the product (eax the lower half).
// Changes: ecx and the flags.
// Uses: x86.
// Replace with: nothing by hand: the C++ code says a * b. The compiler calls this function
//   because this processor's registers hold 32 bits; a port's compiler does it in its own
//   way.
// Evidence: the compiler library's own symbol, __allmul: the code of llmul.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073a450
void _allmul()
{
	__asm
	{
		// Are both upper halves 0? Then one multiplication is enough.
		mov eax, dword ptr [esp + 8]
		mov ecx, dword ptr [esp + 0x10]
		or ecx, eax
		mov ecx, dword ptr [esp + 0xc]
		jne large
		mov eax, dword ptr [esp + 4]
		mul ecx
		ret 0x10
	large:
		// No: the two cross products count only for the upper half.
		push ebx
		mul ecx
		mov ebx, eax
		mov eax, dword ptr [esp + 8]
		mul dword ptr [esp + 0x14]
		add ebx, eax
		mov eax, dword ptr [esp + 8]
		mul ecx
		add edx, ebx
		pop ebx
		ret 0x10
	}
}

// FUNCTION: STARFLEETOP 0x0073a484
void* __cdecl bsearch( const void* key, const void* base, size_t count,
	size_t width, int (__cdecl *compare)( const void*, const void* ) )
{
	const char* first = (const char*)base;
	const char* last = first + ( count - 1 ) * width;
	while ( first <= last )
	{
		size_t half = count >> 1;
		if ( half )
		{
			const char* middle = first + ( count & 1 ? half : half - 1 ) * width;
			int order = compare( key, middle );
			if ( !order )
				return (void*)middle;
			if ( order < 0 )
			{
				last = middle - width;
				count = count & 1 ? half : half - 1;
			}
			else
			{
				first = middle + width;
				count = half;
			}
		}
		else if ( count )
			return compare( key, first ) == 0 ? (void*)first : 0;
		else
			break;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073a510
char* fn_0073a510( char* text )
{
	char* buffer = 0;
	int locked;
	if ( !g_00c7ffdc )
	{
		for ( char* p = text; *p; ++p )
			if ( *p >= 'A' && *p <= 'Z' )
				*p += 'a' - 'A';
		return text;
	}

	InterlockedIncrement( &g_00c81d4c );
	if ( g_00c81d48 )
	{
		InterlockedDecrement( &g_00c81d4c );
		fn_0073b130( 19 );
		locked = 1;
	}
	else
		locked = 0;

	if ( !g_00c7ffdc )
	{
		if ( locked )
			fn_0073b191( 19 );
		else
			InterlockedDecrement( &g_00c81d4c );
		for ( char* q = text; *q; ++q )
			if ( *q >= 'A' && *q <= 'Z' )
				*q += 'a' - 'A';
		return text;
	}

	int size = fn_0073ebbb( g_00c7ffdc, LCMAP_LOWERCASE, text, -1, 0, 0, 0, 1 );
	if ( size && ( buffer = (char*)malloc( size ) ) != 0 &&
		fn_0073ebbb( g_00c7ffdc, LCMAP_LOWERCASE, text, -1, buffer, size, 0, 1 ) )
		strcpy( text, buffer );

	if ( locked )
		fn_0073b191( 19 );
	else
		InterlockedDecrement( &g_00c81d4c );
	free( buffer );
	return text;
}

// FUNCTION: STARFLEETOP 0x0073a644
int __cdecl fscanf( FILE* stream, const char* format, ... )
{
	va_list args;
	va_start( args, format );
	fn_0073a9ef( stream );
	int result = fn_0073cb5b( stream, format, args );
	fn_0073aa41( stream );
	va_end( args );
	return result;
}

// FUNCTION: STARFLEETOP 0x0073a671
void fn_0073a671()
{
	FILETIME now;
	GetSystemTimeAsFileTime( &now );
	g_00c7fed8 = (unsigned __int64)now.dwHighDateTime * 0x100000000ui64 + now.dwLowDateTime;
}

// FUNCTION: STARFLEETOP 0x0073a6a6
char* fn_0073a6a6( const char* src )
{
	if ( src )
	{
		char* dst = (char*)malloc( strlen( src ) + 1 );
		if ( dst )
			return strcpy( dst, src );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073a6d1
int __cdecl _isctype( int ch, int mask )
{
	if ( (unsigned int)ch + 1 <= 256 )
		return g_0088ebd0[ch] & mask;

	char bytes[3];
	int count;
	if ( g_0088ebd0[(unsigned char)( ch >> 8 )] & 0x8000 )
	{
		bytes[0] = (char)( ch >> 8 );
		bytes[1] = (char)ch;
		bytes[2] = 0;
		count = 2;
	}
	else
	{
		bytes[0] = (char)ch;
		bytes[1] = 0;
		count = 1;
	}

	unsigned short flags;
	if ( !fn_00745f7c( 1, bytes, count, &flags, 0, 0, 1 ) )
		return 0;
	return flags & mask;
}

// FUNCTION: STARFLEETOP 0x0073a746
char* __cdecl strtok( char* text, const char* delimiters )
{
	unsigned char map[32];
	const unsigned char* d = (const unsigned char*)delimiters;
	fn_0073c023_Data* data = fn_0073c023();

	for ( int i = 0; i < 32; ++i )
		map[i] = 0;
	do
	{
		map[*d >> 3] |= 1 << ( *d & 7 );
	} while ( *d++ );

	unsigned char* p = (unsigned char*)text;
	if ( !p )
		p = data->field_18;
	while ( ( map[*p >> 3] & ( 1 << ( *p & 7 ) ) ) && *p )
		++p;

	unsigned char* start = p;
	while ( *p )
	{
		if ( map[*p >> 3] & ( 1 << ( *p & 7 ) ) )
		{
			*p++ = 0;
			break;
		}
		++p;
	}
	data->field_18 = p;
	return start == p ? 0 : (char*)start;
}

// FUNCTION: STARFLEETOP 0x0073a7ea
unsigned long fn_0073a7ea( void (__cdecl *entry)( void* ), unsigned int stackSize, void* arg )
{
	unsigned long error = 0;
	fn_0073c023_Data* data = fn_0072ef40( 1, sizeof( fn_0073c023_Data ) );
	HANDLE thread;
	if ( !data )
		goto failed;
	fn_0073c010( data );
	data->field_48 = entry;
	data->field_4c = arg;
	data->field_04 = thread = CreateThread( 0, stackSize, fn_0073a861, data,
		CREATE_SUSPENDED, &data->field_00 );
	if ( !thread )
	{
		error = GetLastError();
		goto failed;
	}
	if ( ResumeThread( thread ) == (DWORD)-1 )
	{
		error = GetLastError();
		goto failed;
	}
	return (unsigned long)thread;

failed:
	::operator delete( data );
	if ( error )
		fn_007376e6( error );
	return (unsigned long)-1;
}

// HYPOTHESIS: not exact because the analysis counts the __except filter and handler (from
// 0x0073a8d5) apart and so ends the function there; every instruction before that agrees.
// FUNCTION: STARFLEETOP 0x0073a861
DWORD __stdcall fn_0073a861( void* parameter )
{
	if ( !TlsSetValue( g_0088f150, parameter ) )
		_amsg_exit( 16 );
	if ( g_0088e904 )
		g_0088e904();

	__try
	{
		((fn_0073c023_Data*)parameter)->field_48( ((fn_0073c023_Data*)parameter)->field_4c );
		fn_0073a8f4();
	}
	__except ( fn_00745616( GetExceptionCode(), GetExceptionInformation() ) )
	{
		fn_0073b683( GetExceptionCode() );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073a8f4
void fn_0073a8f4()
{
	if ( g_0088e908 )
		g_0088e908();

	fn_0073c023_Data* data = fn_0073c023();
	if ( !data )
		_amsg_exit( 16 );
	if ( data->field_04 != INVALID_HANDLE_VALUE )
		CloseHandle( data->field_04 );
	fn_0073c08a( data );
	ExitThread( 0 );
}

// FUNCTION: STARFLEETOP 0x0073a9db
void fn_0073a9db()
{
	fn_00736d7c();
	if ( g_00c7ffb0 )
		fn_007460c5();
}

// FUNCTION: STARFLEETOP 0x0073a9ef
void fn_0073a9ef( FILE* stream )
{
	if ( stream >= &_iob[0] && stream <= &_iob[19] )
		fn_0073b130( 28 + ( stream - _iob ) );
	else
		EnterCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa1e
void fn_0073aa1e( int index, FILE* stream )
{
	if ( index < 20 )
		fn_0073b130( 28 + index );
	else
		EnterCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa41
void fn_0073aa41( FILE* stream )
{
	if ( stream >= &_iob[0] && stream <= &_iob[19] )
		fn_0073b191( 28 + ( stream - _iob ) );
	else
		LeaveCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa70
void fn_0073aa70( int index, FILE* stream )
{
	if ( index < 20 )
		fn_0073b191( 28 + index );
	else
		LeaveCriticalSection( (CRITICAL_SECTION*)( stream + 1 ) );
}

// FUNCTION: STARFLEETOP 0x0073aa93
long fn_0073aa93( tm* value )
{
	return fn_0073aaa1( value, 1 );
}

// Only the operand order of the first `part` sum differs (lea esi, [eax+ecx]).
// Tried: both operand orders, tm_mday in a local, a separate variable for the days.
// FUNCTION: STARFLEETOP 0x0073aaa1
long fn_0073aaa1( tm* value, int local )
{
	int year = value->tm_year;
	if ( year < 69 || year > 139 )
		return -1;
	if ( value->tm_mon < 0 || value->tm_mon > 11 )
	{
		year += value->tm_mon / 12;
		value->tm_mon %= 12;
		if ( value->tm_mon < 0 )
		{
			value->tm_mon += 12;
			--year;
		}
		if ( year < 69 || year > 139 )
			return -1;
	}

	long before = g_0088f7ec[value->tm_mon];
	if ( !( year & 3 ) && value->tm_mon > 1 )
		++before;
	long total = ( year - 70 ) * 365L + ( ( year - 1 ) >> 2 ) - 17 + before;
	long part = total + value->tm_mday;
	if ( total >= 0 ? value->tm_mday >= 0 && part < 0 : value->tm_mday < 0 && part >= 0 )
		return -1;

	total = part * 24;
	if ( part ? total / part != 24 : 0 )
		return -1;
	part = total + value->tm_hour;
	if ( total >= 0 ? value->tm_hour >= 0 && part < 0 : value->tm_hour < 0 && part >= 0 )
		return -1;
	total = part * 60;
	if ( part ? total / part != 60 : 0 )
		return -1;
	part = total + value->tm_min;
	if ( total >= 0 ? value->tm_min >= 0 && part < 0 : value->tm_min < 0 && part >= 0 )
		return -1;
	total = part * 60;
	if ( part ? total / part != 60 : 0 )
		return -1;
	long seconds = total + value->tm_sec;
	if ( total >= 0 ? value->tm_sec >= 0 && seconds < 0 : value->tm_sec < 0 && seconds >= 0 )
		return -1;

	tm* normalized;
	if ( local )
	{
		fn_00740d64();
		seconds += g_0088f5e4;
		normalized = localtime( &seconds );
		if ( !normalized )
			return -1;
		if ( value->tm_isdst > 0 || ( value->tm_isdst < 0 && normalized->tm_isdst > 0 ) )
		{
			seconds += g_0088f5ec;
			normalized = localtime( &seconds );
		}
	}
	else
	{
		normalized = fn_0073ad48( &seconds );
		if ( !normalized )
			return -1;
	}
	*value = *normalized;
	return seconds;
}

// FUNCTION: STARFLEETOP 0x0073ac85
int fn_0073ac85( char* buffer, unsigned int count, const char* format, ... )
{
	FILE stream;
	stream._ptr = stream._base = buffer;
	stream._flag = _IOSTRG | _IOWRT;
	stream._cnt = count;
	va_list args;
	va_start( args, format );
	int result = fn_0073d60c( &stream, format, args );
	if ( --stream._cnt >= 0 )
		*stream._ptr++ = 0;
	else
		fn_0073c1e1( 0, &stream );
	va_end( args );
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Divides one 64-bit whole number by another, both without a sign.
// In: a, then b, each a 64-bit number in two halves on the stack, the lower half first. The
//   function takes them off the stack itself, unlike a normal C function.
// Out: edx:eax is the quotient (eax the lower half).
// Changes: ecx and the flags.
// Uses: x86.
// Replace with: nothing by hand: the C++ code says a / b (unsigned). The compiler calls this
//   function because this processor's registers hold 32 bits; a port's compiler does it in
//   its own way.
// Evidence: the compiler library's own symbol, __aulldiv: the code of ulldiv.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073ace0
void _aulldiv()
{
	__asm
	{
		push ebx
		push esi
		// Does b fit 32 bits? Then divide in two steps, the upper half first. The halves of a
		// are at 0x0c and 0x10 above the stack pointer, those of b at 0x14 and 0x18.
		mov eax, dword ptr [esp + 0x18]
		or eax, eax
		jne large
		mov ecx, dword ptr [esp + 0x14]
		mov eax, dword ptr [esp + 0x10]
		xor edx, edx
		div ecx
		mov ebx, eax
		mov eax, dword ptr [esp + 0xc]
		div ecx
		mov edx, ebx
		jmp done
	large:
		// b has more than 32 bits. Halve both numbers until it has not, and divide: that gives
		// the answer or one too many.
		mov ecx, eax
		mov ebx, dword ptr [esp + 0x14]
		mov edx, dword ptr [esp + 0x10]
		mov eax, dword ptr [esp + 0xc]
	halve:
		shr ecx, 1
		rcr ebx, 1
		shr edx, 1
		rcr eax, 1
		or ecx, ecx
		jne halve
		div ebx
		mov esi, eax
		// Multiply back and compare with a; if it is larger, take one less.
		mul dword ptr [esp + 0x18]
		mov ecx, eax
		mov eax, dword ptr [esp + 0x14]
		mul esi
		add edx, ecx
		jb oneLess
		cmp edx, dword ptr [esp + 0x10]
		ja oneLess
		jb quotient
		cmp eax, dword ptr [esp + 0xc]
		jbe quotient
	oneLess:
		dec esi
	quotient:
		xor edx, edx
		mov eax, esi
	done:
		pop esi
		pop ebx
		ret 0x10
	}
}

// FUNCTION: STARFLEETOP 0x0073ad48
tm* fn_0073ad48( const long* value )
{
	long seconds = *value;
	int leap = 0;
	fn_0073c023_Data* data = fn_0073c023();
	if ( seconds < 0 )
		return 0;

	tm* result;
	if ( !data->field_40 && !( data->field_40 = (tm*)malloc( sizeof( tm ) ) ) )
		result = &g_00c7fee8;
	else
		result = data->field_40;

	int cycles = seconds / 126230400L;
	seconds -= cycles * 126230400L;
	int year = 70 + cycles * 4;
	if ( seconds >= 31536000L )
	{
		++year;
		seconds -= 31536000L;
		if ( seconds >= 31536000L )
		{
			++year;
			seconds -= 31536000L;
			if ( seconds >= 31622400L )
			{
				++year;
				seconds -= 31622400L;
			}
			else
				leap = 1;
		}
	}
	result->tm_year = year;
	result->tm_yday = seconds / 86400L;
	seconds -= result->tm_yday * 86400L;
	const int* days = leap ? g_0088f7b8 : g_0088f7ec;
	int month = 1;
	while ( days[month] < result->tm_yday )
		++month;
	result->tm_mon = --month;
	result->tm_mday = result->tm_yday - days[month];
	result->tm_wday = ( *value / 86400L + 4 ) % 7;
	result->tm_hour = seconds / 3600L;
	seconds -= result->tm_hour * 3600L;
	result->tm_min = seconds / 60;
	result->tm_sec = seconds - result->tm_min * 60;
	result->tm_isdst = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x0073ae52
unsigned long __cdecl _beginthreadex( void* security, unsigned int stackSize,
	unsigned (__stdcall *entry)( void* ), void* arg, unsigned int flags, unsigned* id )
{
	unsigned long error = 0;
	fn_0073c023_Data* data = fn_0072ef40( 1, sizeof( fn_0073c023_Data ) );
	if ( data )
	{
		fn_0073c010( data );
		data->field_04 = INVALID_HANDLE_VALUE;
		data->field_48ex = entry;
		data->field_4c = arg;
		HANDLE thread = CreateThread( (LPSECURITY_ATTRIBUTES)security, stackSize,
			fn_0073aebd, data, flags, (LPDWORD)id );
		if ( thread )
			return (unsigned long)thread;
		error = GetLastError();
	}
	::operator delete( data );
	if ( error )
		fn_007376e6( error );
	return 0;
}

// HYPOTHESIS: not exact because the analysis counts the __except filter and handler (from
// 0x0073af3a) apart and so ends the function there; every instruction before that agrees.
// FUNCTION: STARFLEETOP 0x0073aebd
DWORD __stdcall fn_0073aebd( void* parameter )
{
	if ( !TlsSetValue( g_0088f150, parameter ) )
		_amsg_exit( 16 );
	((fn_0073c023_Data*)parameter)->field_00 = GetCurrentThreadId();
	if ( g_0088e904 )
		g_0088e904();

	__try
	{
		fn_0073af59( ((fn_0073c023_Data*)parameter)->field_48ex( ((fn_0073c023_Data*)parameter)->field_4c ) );
	}
	__except ( fn_00745616( GetExceptionCode(), GetExceptionInformation() ) )
	{
		fn_0073b683( GetExceptionCode() );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0073af59
void fn_0073af59( unsigned int code )
{
	if ( g_0088e908 )
		g_0088e908();

	fn_0073c023_Data* data = fn_0073c023();
	if ( !data )
		_amsg_exit( 16 );
	fn_0073c08a( data );
	ExitThread( code );
}

// FUNCTION: STARFLEETOP 0x0073af90
unsigned char* __cdecl _mbsrchr( const unsigned char* text, unsigned int ch )
{
	const unsigned char* last = 0;
	if ( !g_00c81b3c )
		return (unsigned char*)strrchr( (const char*)text, ch );

	fn_0073b130( 25 );
	do
	{
		unsigned int current = *text;
		if ( g_00c81c41[(unsigned char)current] & 4 )
		{
			if ( *++text )
			{
				current = ( current << 8 ) | *text;
				if ( ch == current )
					last = text - 1;
			}
			else if ( !last )
				last = text;
		}
		else if ( ch == current )
			last = text;
	} while ( *text++ );
	fn_0073b191( 25 );
	return (unsigned char*)last;
}
