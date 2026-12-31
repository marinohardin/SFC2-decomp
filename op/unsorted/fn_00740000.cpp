// Unit:      unsorted/fn_00740000.cpp
// Functions: 0x00740005 to 0x00740d92, 47 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>
#include <errno.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern int g_00c800b8;
void fn_0073b130( int lock );
void fn_0073b191( int lock );
void fn_00740d92();

extern unsigned short* g_0088ebd4;
int fn_00749bdd( unsigned long kind, const wchar_t* text, int count, unsigned short* out, int page, int locale );

int fn_00749b4b( double value );
extern "C" double __cdecl _frnd( double value );
extern const double g_0079e100;

struct fn_00740ba8_File
{
	HANDLE field_00;
	unsigned char field_04;
	char field_05;
	int field_08;
	CRITICAL_SECTION field_0c;
};

extern fn_00740ba8_File* g_00c81a20[];
extern int g_00c81b20;

unsigned long* fn_00737762();
void fn_00746cc2( int fd );
void fn_00746d21( int fd );
int fn_007409cf( int fd, void* buffer, unsigned int count );

extern double g_0088f3d0;
extern double g_0088f3d8;
extern double g_0088f3f0;
int fn_00740357( double value );

extern "C" void __cdecl _amsg_exit( int code );

void fn_007376e6( unsigned long error );
long fn_0073c826( int fd, long offset, int origin );

extern int g_0088f688;
extern int g_0088f678;
extern int g_00c80000;
extern TIME_ZONE_INFORMATION g_00c80008;
extern long g_0088f5e4;
extern int g_0088f5e8;
extern long g_0088f5ec;
extern unsigned int g_00c7ffec;
extern char* g_0088f670[2];
extern char* g_00c800b4;
char* fn_00749da2( const char* name );
void fn_007364c0( char* dst, const char* src );
long fn_0073641f( const char* text );

#include <malloc.h>

extern int g_00c7fffc;
extern char g_0090e434[];
unsigned int fn_007405c5( const wchar_t* text, unsigned int limit );

// The compiler's runtime library, floating-point mathematics: the routines that do the work of
// exp, atan2 and their relatives. They share a frame, set up by _ctrandisp1 or _ctrandisp2. At 0x90
// below ebp is the kind of the result: 0xfe "check its size", 1 outside the domain, 2 division by
// zero, 3 too large, 4 too small. At 0xa0 below ebp is a copy of the x87 status, two bytes. cl and
// ch are not 0 where the last and the first argument is negative.
extern "C" void _rttospop();			// 0x0073df98
extern "C" void _rtzeronpop();			// 0x0073dfa6
extern "C" void _rtonepop();			// 0x0073dfab
extern "C" void _rtindfpop();			// 0x0073e046
extern "C" void _rtindfnpop();			// 0x0073e048
extern "C" void _rttosnpopde();
extern "C" void _rtchsifneg();
extern "C" void _ffexpm1();
extern "C" void _fFATN2();
extern "C" void _rtpiby2();
extern "C" void _safe_fdivr();			// 0x007495b1, a division for faulty Pentium processors
extern int g_00c7fea8;			// 1 on a Pentium that divides wrongly
extern "C" char _infinity[10];			// 0x0088f510, 10-byte float
extern "C" char _minfinity[10];			// 0x0088f51a, minus infinity
extern "C" char _piby2[10];			// 0x0088f17a, half of pi
extern char g_0088f52e[10];			// the largest exponent of 2 a 10-byte float has room for
extern double g_0088f542;			// 0.5

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes x to the power y, for the form of pow() that works through the shared frame.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is y, st(1) is x, ch is not 0 if x is negative.
// Out: st(0) is the result.
// Changes: eax, edx, the flags.
// Uses: x86, x87.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Layout: jumps by a short distance into _fFEXP (0x00740031), which stands straight after it:
//   13 bytes into it, and 69 bytes into it.
// Evidence: no name: the library's object 87tran.obj has no symbol for it.
// Unclaimed (STARFLEETOP 0x00740020): the function list gives it 46 bytes, which run into
// _fFEXP. With a row of 17 bytes it is exact.
extern "C" __declspec(naked)
void __cdecl fn_00740020()
{
	__asm
	{
		mov byte ptr [ebp - 0x90], 0xfe
		// A negative x needs a whole-number y: that is settled at 0x00740076.
		or ch, ch
		_emit 0x75		// jne to 0x00740076
		_emit 0x4b
		// y * log2(x), then on as for the exponential.
		fxch st(1)
		fyl2x
		_emit 0xeb		// jmp to 0x0074003e
		_emit 0x0d
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes e to the power x, through 2 to the power x. The code for x to the power y,
//   just before it, ends here too.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is x.
// Out: st(0) is the result.
// Changes: eax, ch, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp).
// Layout: the code at 0x00740020 jumps into it by a short distance.
// Evidence: the compiler library's own symbol, __fFEXP: the code of 87tran.obj in LIBCMT.LIB
//   is the code here.
// Unclaimed (STARFLEETOP 0x00740031): the function list cuts this function in pieces
// (0x00740031 and 0x0074008e; the one before runs into it), so the harness cannot compare it
// whole. The bytes are the original's 103.
extern "C" __declspec(naked)
void __cdecl _fFEXP()
{
	__asm
	{
		mov byte ptr [ebp - 0x90], 0xfe
		// e to the power x is 2 to the power (x * log2(e)). ch = 0: a positive result.
		xor ch, ch
		fldl2e
		fmulp st(1), st(0)
	power:
		// 2 to the power of the part after the point, less 1; then add the 1.
		call _ffexpm1
		fld1
		faddp st(1), st(0)
		// The part after the point was taken without its sign: if it was negative, divide 1 by
		// the result. On a Pentium that divides wrongly, a library routine divides.
		test byte ptr [ebp - 0x9f], 1
		je scaleUp
		fld1
		cmp dword ptr [g_00c7fea8], 1
		_emit 0x74		// je to 0x0074005f
		_emit 0x04
		fdivrp st(1), st(0)
		jmp scaleUp
		call _safe_fdivr
	scaleUp:
		// Multiply by 2 to the power of the whole part, unless that is zero.
		test dl, 0x40
		jne setSign
		fscale
	setSign:
		// Change the sign if ch asks for it.
		or ch, ch
		je done
		fchs
	done:
		jmp _rttospop
	negativeBase:
		// x to the power y with a negative x (from 0x00740020). Is y whole? eax = 0 no, 1 odd,
		// 2 even. ch = "change the sign" for an odd one. Go back to do the work on x without
		// its sign.
		call _ffexpm1 + 0x43
		or eax, eax
		je invalid
		xor ch, ch
		cmp eax, 2
		je whole
		not ch
	whole:
		fxch st(1)
		fabs
		_emit 0xeb		// jmp to 0x0074002d
		_emit 0x9f
	one:
		jmp _rtonepop
	invalid:
		// No result: "not a number".
		jmp _rtindfpop
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Rounds a number to a whole number, as the floating-point settings say: to the nearest
//   one, or up or down. floor and the check of pow use it, after they set the rounding they
//   want.
// In: x, on the stack (the normal C convention).
// Out: st(0) is the result.
// Changes: nothing.
// Uses: x86, x87.
// Replace with: nothing of its own: only the library's floor (0x0073967f) and a helper of pow
//   (0x00740357) reach it, and it goes away when they are replaced. Standard C has the same
//   as rint (<math.h>).
// Evidence: the compiler library's own symbol, __frnd: the code of frnd.obj in LIBCMT.LIB is
//   the code here.
// FUNCTION: STARFLEETOP 0x00740005
extern "C" double __cdecl _frnd(double x)
{
	double result;
	__asm
	{
		fld x
		// Round it.
		frndint
		fstp result
	}
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives infinity as the result of the mathematical function at work, and reports it as
//   a division by zero.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) and st(1) are the arguments.
// Out: st(0) is infinity; the arguments are gone; the kind of the result at 0x90 below ebp is
//   2.
// Changes: nothing else.
// Uses: x86, x87.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Evidence: the compiler library's own symbol, __rtinfpopse: the code of 87tran.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00740098
void __cdecl _rtinfpopse()
{
	__asm
	{
		fstp st(0)
		// A second entry, _rtinfnpopse, for when only one number is to go.
		fstp st(0)
		fld tbyte ptr [_infinity]
		// The kind of the result: 2, division by zero.
		mov byte ptr [ebp - 0x90], 2
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the natural logarithm of x. After it, in the same piece of code, stand short
//   endings that the exponential and the power use for zero, infinity and exponents out of
//   range.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is x.
// Out: st(0) is the result.
// Changes: eax and the flags; the kind of the result.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp).
// Layout: jumps by a short distance into _fFEXP (to 0x00740093, before it); _rtforexpinf and
//   _ffexpm1, after it, jump into it in the same way.
// Evidence: the compiler library's own symbol, __fFLN: the code of 87tran.obj in LIBCMT.LIB
//   is the code here.
// Note: nothing in this game reaches the logarithm itself; the endings are reached through
//   _ffexpm1 and _rtforexpinf.
// Unclaimed (STARFLEETOP 0x007400aa): the function list cuts this function in pieces
// (0x007400aa, 0x007400c4, 0x007400d4, 0x007400d9, 0x007400dd, 0x007400e8, 0x007400ed and
// 0x00740129), so the harness cannot compare it whole. The bytes are the original's 181.
extern "C" __declspec(naked)
void __cdecl _fFLN()
{
	__asm
	{
		// ln(2) * log2(x), for an x above zero.
		fldln2
		fxch st(1)
		ftst
		fstsw word ptr [ebp - 0xa0]
		wait
		test byte ptr [ebp - 0x9f], 0x41
		_emit 0x75		// jne to 0x00740093
		_emit 0xd2
		fyl2x
		ret
	ofZero:
		// The logarithm of zero: minus infinity, as a division by zero.
		mov byte ptr [ebp - 0x90], 2
		fstp st(0)
		fld tbyte ptr [_minfinity]
		ret
	ofInfinity:
		// The logarithm of an infinity: itself if positive, else no result.
		or cl, cl
		jne invalid
		ret
	base10:
		// The logarithm to base 10, and below it the natural one, with a test of the sign in
		// cl.
		fldlg2
		jmp signedLogarithm
	signedNatural:
		fldln2
	signedLogarithm:
		fxch st(1)
		or cl, cl
		_emit 0x75		// jne to 0x00740093
		_emit 0xae
		fyl2x
		ret
	one:
		// Something to the power zero: 1.
		jmp _rtonepop
	powerOfZero:
		// Zero to the power y. eax = 0 if y is no whole number, 1 odd, 2 even. For a positive
		// y the result is zero, for a negative one infinity; it takes the sign of the zero for
		// an odd y.
		call _ffexpm1 + 0x43
		fstp st(0)
		fstp st(0)
		or cl, cl
		jne negativePower
		fldz
		cmp eax, 1
		jne done
		or ch, ch
		je done
		fchs
	done:
		ret
	negativePower:
		mov byte ptr [ebp - 0x90], 2
		fld tbyte ptr [_infinity]
		cmp eax, 1
		jne done
		or ch, ch
		je done
		fchs
		jmp done
	dropOne:
		// The result is zero.
		fstp st(0)
	zero:
		jmp _rtzeronpop
	dropInvalid:
		// There is no result: "not a number".
		fstp st(0)
	invalid:
		jmp _rtindfnpop
	outOfRange:
		// From _ffexpm1, for an exponent too large to work with: leave that function for good.
		// The result is infinity, with its sign from ch, for a positive exponent.
		pop eax
		ftst
		fstsw word ptr [ebp - 0xa0]
		wait
		test byte ptr [ebp - 0x9f], 1
		jne tooSmall
		fstp st(0)
		fld tbyte ptr [_infinity]
		or ch, ch
		je doneInfinity
		fchs
	doneInfinity:
		ret
	tooSmall:
		// For a negative one it is zero, and too small.
		mov byte ptr [ebp - 0x90], 4
		jmp _rtzeronpop
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives infinity as the result of the mathematical function at work, and reports it as
//   too large.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) and st(1) are the arguments.
// Out: st(0) is infinity; the arguments are gone; the kind of the result at 0x90 below ebp is
//   3.
// Changes: nothing else.
// Uses: x86, x87.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Evidence: the compiler library's own symbol, __rtinfpop: the code of 87tran.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0074015f
void __cdecl _rtinfpop()
{
	__asm
	{
		fstp st(0)
		// A second entry, _rtinfnpop, for when only one number is to go.
		fstp st(0)
		fld tbyte ptr [_infinity]
		// The kind of the result: 3, too large.
		mov byte ptr [ebp - 0x90], 3
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives e to the power of an infinity: zero for minus infinity, infinity for plus
//   infinity.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is the infinity; cl is not 0 if it is negative.
// Out: st(0) is the result.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp).
// Layout: jumps by a short distance into _fFLN (to 0x00740124, before it).
// Evidence: the compiler library's own symbol, _rtforexpinf: the code of 87tran.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x00740171): the function list gives it 18 bytes, which run into
// _ffexpm1. With a row of 13 bytes it is exact.
extern "C" __declspec(naked)
void __cdecl _rtforexpinf()
{
	__asm
	{
		// Negative: the result is zero (0x00740124).
		or cl, cl
		_emit 0x75		// jne to 0x00740124
		_emit 0xaf
		// Positive: it is infinity.
		fstp st(0)
		fld tbyte ptr [_infinity]
		ret
	}
}

int __cdecl fn_00740227(double x, double y, double* result);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes 2 to the power of the part of x after the point, less 1, and hands over the
//   whole part. Two more small routines stand after it.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is x; ch says whether the final result is to change its
//   sign.
// Out: st(0) is the result, for the part after the point without its sign; st(1) is the whole
//   part; dl and the status below ebp describe both.
// Changes: eax, dl and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp).
// Layout: jumps by a short distance into _fFLN (to 0x00740130, before it).
// Evidence: the compiler library's own symbol, __ffexpm1: the code of 87tran.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x0074017e): the function list cuts this function in pieces
// (0x0074017e, 0x007401c1 and 0x007401f5), so the harness cannot compare it whole. The bytes
// are the original's 169.
extern "C" __declspec(naked)
void __cdecl _ffexpm1()
{
	__asm
	{
		// Is x too large for the result to have an exponent at all? Then 0x00740130 ends the
		// work.
		fld st(0)
		fabs
		fld tbyte ptr [g_0088f52e]
		fcompp
		fstsw word ptr [ebp - 0xa0]
		wait
		test byte ptr [ebp - 0x9f], 0x41
		_emit 0x75		// jne to 0x00740130
		_emit 0x95
		// Split x into the nearest whole number and the rest. dl keeps the status of the whole
		// number (zero or not).
		fld st(0)
		frndint
		ftst
		fstsw word ptr [ebp - 0xa0]
		wait
		mov dl, byte ptr [ebp - 0x9f]
		fxch st(1)
		fsub st(0), st(1)
		// Keep the status of the rest (its sign) for the caller, then drop that sign.
		ftst
		fstsw word ptr [ebp - 0xa0]
		fabs
		// 2 to the power of the rest, less 1.
		f2xm1
		ret
	oddOrEven:
		// A small routine of its own: is st(0) whole? eax = 0 no, 1 odd, 2 even.
		fld st(0)
		frndint
		fcomp st(1)
		fstsw ax
		sahf
		jne notWhole
		// Half of it whole too: even.
		fld st(0)
		fmul qword ptr [g_0088f542]
		fld st(0)
		frndint
		fcompp
		fstsw ax
		sahf
		je isEven
		mov eax, 1
	known:
		ret
	notWhole:
		mov eax, 0
		jmp known
	isEven:
		mov eax, 2
		jmp known
	specialPower:
		// Another: x to the power y with an infinity among them. Save the whole state of the
		// floating-point unit, let the C function at 0x00740227 decide by cases, and restore
		// the state. If it found no answer, mark the result as an error.
		push esi
		sub esp, 0x74
		mov esi, esp
		push esi
		sub esp, 8
		fstp qword ptr [esp]
		sub esp, 8
		fstp qword ptr [esp]
		fsave [esi + 8]
		call fn_00740227
		add esp, 0x14
		frstor [esi + 8]
		fld qword ptr [esi]
		add esp, 0x74
		pop esi
		test eax, eax
		je done
		jmp _rttosnpopde
	done:
		ret
	}
}

// MATCH-ONLY: the volatile accesses keep the original's stores and loads of each double. exponent is
// also reached as ( &base )[1], the next argument on the stack: under one name for both, the compiler
// joins a store and the load after it into one fst.
// FUNCTION: STARFLEETOP 0x00740227
int fn_00740227( double base, double exponent, double* result )
{
	int error = 0;
	volatile double magnitude = base < 0.0 ? -base : *(volatile double*)&base;
	if ( ( (unsigned long*)&exponent )[1] == 0x7ff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			*result = g_0088f3d0;
		else if ( magnitude < 1.0 )
			*result = 0.0;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&exponent )[1] == 0xfff00000 && !( (unsigned long*)&exponent )[0] )
	{
		if ( magnitude > 1.0 )
			*result = 0.0;
		else if ( magnitude < 1.0 )
			*result = g_0088f3d0;
		else
		{
			*result = g_0088f3d8;
			error = 1;
		}
	}
	else if ( ( (unsigned long*)&base )[1] == 0x7ff00000 && !( (unsigned long*)&base )[0] )
	{
		if ( exponent > 0.0 )
			*result = g_0088f3d0;
		else if ( exponent < 0.0 )
			*result = 0.0;
		else
			*result = 1.0;
	}
	else if ( ( (unsigned long*)&base )[1] == 0xfff00000 && !( (unsigned long*)&base )[0] )
	{
		int parity = fn_00740357( exponent );
		if ( exponent > 0.0 )
		{
			*(volatile double*)&exponent = parity == 1 ? -g_0088f3d0 : g_0088f3d0;
			*result = ( (volatile double*)&base )[1];
		}
		else if ( exponent < 0.0 )
		{
			( (volatile double*)&base )[1] = parity == 1 ? g_0088f3f0 : 0.0;
			*result = *(volatile double*)&exponent;
		}
		else
			*result = 1.0;
	}
	return error;
}

// HYPOTHESIS: the original stores each double and loads it back (fstp, fld), as the compiler does with
// /Op; with this unit's flags it merges the pair into one fst. Volatile locals, reference casts and
// inline helpers all give the fst.
// MATCH-ONLY: the volatile accesses keep the two stores.
// FUNCTION: STARFLEETOP 0x00740357
int fn_00740357( double value )
{
	if ( !( fn_00749b4b( value ) & 0x90 ) )
	{
		volatile double rounded = _frnd( value );
		if ( rounded == value )
		{
			value = value / g_0079e100;
			return _frnd( *(volatile double*)&value ) == value ? 2 : 1;
		}
	}
	return 0;
}

// Maps a wide string for a locale through the wide API, or through the ANSI one where the system has
// no wide version. g_00c7fffc remembers which: 1 wide, 2 ANSI.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x007403bc
int fn_007403bc( unsigned long locale, unsigned long flags, const wchar_t* src, int count, wchar_t* dest, int size, int page )
{
	if ( g_00c7fffc == 0 )
	{
		if ( LCMapStringW( 0, LCMAP_LOWERCASE, L"", 1, 0, 0 ) != 0 )
			g_00c7fffc = 1;
		else if ( LCMapStringA( 0, LCMAP_LOWERCASE, g_0090e434, 1, 0, 0 ) != 0 )
			g_00c7fffc = 2;
		else
			return 0;
	}
	if ( count > 0 )
		count = fn_007405c5( src, count );
	if ( g_00c7fffc == 1 )
		return LCMapStringW( locale, flags, src, count, dest, size );
	if ( g_00c7fffc == 2 )
	{
		// MATCH-ONLY: the original's frame has one word that nothing reads or writes; the unused
		// local gives it. The names and the order of the locals decide the order of their slots.
		char* result;
		int inputSize;
		char* input;
		int outputSize = 0;
		int mapped;
		if ( page == 0 )
			page = g_00c7ffec;
		inputSize = WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, src, count, 0, 0, 0, 0 );
		if ( inputSize == 0 )
			return 0;
		__try
		{
			input = (char*)_alloca( inputSize );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			input = 0;
		}
		if ( input == 0 )
			return 0;
		if ( WideCharToMultiByte( page, WC_COMPOSITECHECK | WC_SEPCHARS, src, count, input, inputSize, 0, 0 ) == 0 )
			return 0;
		mapped = LCMapStringA( locale, flags, input, inputSize, 0, 0 );
		if ( mapped == 0 )
			return 0;
		__try
		{
			result = (char*)_alloca( mapped );
		}
		__except ( EXCEPTION_EXECUTE_HANDLER )
		{
			result = 0;
		}
		if ( result == 0 )
			return 0;
		if ( LCMapStringA( locale, flags, input, inputSize, result, mapped ) == 0 )
			return 0;
		if ( flags & LCMAP_SORTKEY )
		{
			if ( size != 0 )
				strncpy( (char*)dest, result, size < mapped ? size : mapped );
		}
		else
		{
			if ( size == 0 )
				mapped = MultiByteToWideChar( page, MB_PRECOMPOSED, result, mapped, 0, 0 );
			else
				mapped = MultiByteToWideChar( page, MB_PRECOMPOSED, result, mapped, dest, size );
			if ( mapped == 0 )
				return 0;
		}
		return mapped;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x007405c5
unsigned int fn_007405c5( const wchar_t* text, unsigned int limit )
{
	const wchar_t* end = text;
	unsigned int left = limit;
	while ( left-- && *end )
		++end;
	if ( !*end )
		return end - text;
	return limit;
}

// FUNCTION: STARFLEETOP 0x007405f5
int fn_007405f5( wchar_t ch, unsigned short mask )
{
	unsigned short flags;
	if ( ch == 0xffff )
		return 0;
	if ( ch < 256 )
		flags = g_0088ebd4[ch];
	else if ( !fn_00749bdd( 1, &ch, 1, &flags, 0, 0 ) )
		return 0;
	return flags & mask;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Three short beginnings, for the arc sine, the arc cosine and the arc tangent. Each
//   arranges two numbers and the signs and goes on inside _fFATN2, which computes the angle.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is x; cl is not 0 if x is negative.
// Out: st(0) is the angle.
// Changes: cl, ch and the flags.
// Uses: x86, x87.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Layout: jumps by a short distance into _fFATN2 (to 0x0074067b), which stands straight after
//   it.
// Evidence: no name: the library's object 87triga.obj has no symbol for it.
// Unclaimed (STARFLEETOP 0x00740650): the function list cuts this function in pieces
// (0x00740650, 0x00740659 and 0x00740662), so the harness cannot compare it whole. The bytes
// are the original's 28.
extern "C" __declspec(naked)
void __cdecl fn_00740650()
{
	__asm
	{
		// The arc sine: the angle whose tangent is |x| divided by the square root of (1 - x *
		// x). It takes the sign of x.
		call _fFATN2 + 0x20
		xchg ch, cl
		_emit 0xeb		// jmp to 0x0074067b
		_emit 0x22
		// The arc cosine: the same with the two numbers exchanged, and pi minus the result for
		// a negative x.
		call _fFATN2 + 0x20
		fxch st(1)
		_emit 0xeb		// jmp to 0x0074067b
		_emit 0x19
		// The arc tangent: the tangent is |x| divided by 1, and the result takes the sign of
		// x.
		fabs
		fld1
		mov ch, cl
		xor cl, cl
		_emit 0xeb		// jmp to 0x0074067b
		_emit 0x0f
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the angle of the point (x, y) seen from the origin.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp; st(0) is x and st(1) is y; cl is not 0 if x is negative, ch if y
//   is.
// Out: st(0) is the angle, in radians.
// Changes: ch and the flags; the kind of the result is "check its size".
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Layout: the code at 0x00740650 jumps into it by a short distance.
// Evidence: the compiler library's own symbol, __fFATN2: the code of 87triga.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x0074066c): the function list cuts this function in pieces
// (0x0074066c and 0x0074068c), so the harness cannot compare it whole. The bytes are the
// original's 80.
extern "C" __declspec(naked)
void __cdecl _fFATN2()
{
	__asm
	{
		mov byte ptr [ebp - 0x90], 0xfe
		// Drop the signs of both; cl and ch have them.
		fabs
		fxch st(1)
		fabs
		fxch st(1)
		// The angle whose tangent is y / x.
		fpatan
		// x negative: pi minus the angle.
		or cl, cl
		je setSign
		fldpi
		fsubrp st(1), st(0)
	setSign:
		// y negative: change the sign.
		or ch, ch
		je done
		fchs
	done:
		ret
	sideOfTriangle:
		// A small routine of its own, for the arc sine and arc cosine: the square root of (1 -
		// |x|) * (1 + |x|), with |x| under it. ch = 0.
		fabs
		fld st(0)
		fld st(0)
		fld1
		fsubrp st(1), st(0)
		fxch st(1)
		fld1
		faddp st(1), st(0)
		fmulp st(1), st(0)
		ftst
		fstsw word ptr [ebp - 0xa0]
		wait
		test byte ptr [ebp - 0x9f], 1
		jne invalid
		xor ch, ch
		fsqrt
		ret
	invalid:
		// x is outside -1 to 1: leave that function for good, the result is "not a number".
		pop eax
		jmp _rtindfpop
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives half of pi as the result of the mathematical function at work.
// In: st(0) is a number no longer needed.
// Out: st(0) is half of pi.
// Changes: nothing else.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Evidence: the compiler library's own symbol, __rtpiby2: the code of 87triga.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007406bc
void __cdecl _rtpiby2()
{
	__asm
	{
		fstp st(0)
		fld tbyte ptr [_piby2]
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives the angle of the point (x, y) when y is zero (or x an infinity): zero or pi.
// In: st(0) is x and st(1) is y; cl is not 0 if x is negative, ch if y is.
// Out: st(0) is the angle, in radians.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Evidence: the compiler library's own symbol, _rtforatn20: the code of 87triga.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x007406c5): the function list cuts this function in pieces
// (0x007406c5 and 0x007406db), so the harness cannot compare it whole. The bytes are the
// original's 29.
extern "C" __declspec(naked)
void __cdecl _rtforatn20()
{
	__asm
	{
		fstp st(0)
		// x positive: the angle is zero.
		or cl, cl
		je zero
		// x negative: it is pi, with the sign of y.
		fstp st(0)
		fldpi
		or ch, ch
		je done
		fchs
	done:
		ret
	zero:
		jmp _rtzeronpop
	invalid:
		// A separate ending, reached only through the tables: "not a number".
		fstp st(0)
		jmp _rtindfnpop
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives the angle of the point (x, y) when x is zero (or y an infinity): half of pi,
//   with the sign of y.
// In: st(0) is x and st(1) is y; ch is not 0 if y is negative.
// Out: st(0) is the angle, in radians.
// Changes: cl and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Evidence: the compiler library's own symbol, _rtforatnby0: the code of 87triga.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x007406e2): the function list has no row for it. With a row of 16
// bytes it is exact.
extern "C" __declspec(naked)
void __cdecl _rtforatnby0()
{
	__asm
	{
		fstp st(0)
		// The sign of y is the one to use.
		mov cl, ch
		jmp half
	half:
		call _rtpiby2
		jmp _rtchsifneg
	}
}

extern "C" int _matherr_flag;			// 0x0088ffc8
extern "C" void _trandisp1();			// 0x0073dea0
extern "C" void _trandisp2();			// 0x0073df07
extern "C" void _ctrandisp2();

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs a mathematical function of two numbers from its table, when the numbers are
//   already in the x87 registers.
// In: edx is the table of the function; st(1) and st(0) are the two numbers.
// Out: st(0) is the result, in place of both.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (_CIatan2).
// Layout: calls the 80th byte of _ctrandisp2 (0x0074077b), so it needs that function as the
//   original has it.
// Evidence: the compiler library's own symbol, __cintrindisp2: the code of 87cdisp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00740700
void __cdecl _cintrindisp2()
{
	__asm
	{
		// A frame of 720 bytes, as that of _ctrandisp2, which has the notes on its places.
		push ebp
		mov ebp, esp
		add esp, 0xfffffd30
		push ebx
		// Keep the program's floating-point settings.
		fstcw word ptr [ebp - 0xa4]
		wait
		// If _matherr_flag is 0, keep copies of the two numbers for an error report.
		cmp dword ptr [_matherr_flag], 0
		je keep
	run:
		// Look up the kinds of the two numbers in the table and run the routine it names; the
		// result is left in st(0).
		call _trandisp2
		// Say that there are two numbers and that they came in the registers, and check the
		// result with the second half of _ctrandisp2.
		or byte ptr [ebp - 0x2c8], 3
		call _ctrandisp2 + 79
		pop ebx
		leave
		ret
	keep:
		fxch st(1)
		fst qword ptr [ebp - 0x86]
		fxch st(1)
		fst qword ptr [ebp - 0x7e]
		jmp run
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs a mathematical function of one number from its table, when the number is already
//   in an x87 register.
// In: edx is the table of the function; st(0) is the number.
// Out: st(0) is the result, in its place.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (_CIexp).
// Layout: calls the 80th byte of _ctrandisp2 (0x0074077b), so it needs that function as the
//   original has it.
// Evidence: the compiler library's own symbol, __cintrindisp1: the code of 87cdisp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0074073e
void __cdecl _cintrindisp1()
{
	__asm
	{
		// A frame of 720 bytes, as that of _ctrandisp2.
		push ebp
		mov ebp, esp
		add esp, 0xfffffd30
		push ebx
		// Keep the program's floating-point settings.
		fstcw word ptr [ebp - 0xa4]
		// If _matherr_flag is 0, keep a copy of the number for an error report.
		cmp dword ptr [_matherr_flag], 0
		je keep
	run:
		// Look up the kind of the number in the table and run the routine it names.
		call _trandisp1
		// Say that there is one number and that it came in a register, and check the result
		// with the second half of _ctrandisp2.
		or byte ptr [ebp - 0x2c8], 1
		and byte ptr [ebp - 0x2c8], 0xfd
		call _ctrandisp2 + 79
		pop ebx
		leave
		ret
	keep:
		fst qword ptr [ebp - 0x86]
		jmp run
	}
}

extern "C" void _fload();				// 0x0074092e, loads a double on the x87 stack
extern "C" void _trandisp2();			// 0x0073df07, the search in the table
extern "C" int __fastflag;			// 0x00c7fea4, not 0: skip the checks of results
// 0x00747512, the report of an error
extern "C" void __cdecl _87except(int function, void* record, unsigned short* settings);
extern double g_007bc040;				// the largest double
extern double g_007bc048;				// the smallest double with full precision
extern double g_007bc050;				// -1536.0
extern double g_007bc058;				// 1536.0
extern double g_007bc060;				// infinity
extern double g_007bc068;				// 0.0

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs a mathematical function of two arguments given as a table: loads the arguments,
//   goes to the routine the table names for their kinds, checks the result and reports an
//   error if there is one.
// In: edx is the table of the function; the return address and the function's two doubles are
//   on the stack, as the function got them.
// Out: st(0) is the result.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Evidence: the compiler library's own symbol, __ctrandisp2: the code of 87cdisp.obj in
//   LIBCMT.LIB is the code here.
// Note: _ctrandisp1 and the two _cintrindisp routines use its second half, from 0x007407c3 or
//   0x007407ca.
// Unclaimed (STARFLEETOP 0x0074077b): the function list cuts this function in pieces
// (0x0074077b, 0x007407c3 and 0x007407ca), so the harness cannot compare it whole. The bytes
// are the original's 384.
extern "C" __declspec(naked)
void __cdecl _ctrandisp2()
{
	__asm
	{
		// A frame of 720 bytes. ebx is kept, for the C convention.
		push ebp
		mov ebp, esp
		add esp, 0xfffffd30
		push ebx
		// Load both arguments on the x87 stack.
		push dword ptr [ebp + 0xc]
		push dword ptr [ebp + 8]
		call _fload
		add esp, 8
		push dword ptr [ebp + 0x14]
		push dword ptr [ebp + 0x10]
		call _fload
		add esp, 8
		// Keep the program's floating-point settings.
		fstcw word ptr [ebp - 0xa4]
		// Say that there are two arguments and that the result starts as "right".
		or byte ptr [ebp - 0x2c8], 2
		mov byte ptr [ebp - 0x8f], 1
		// Look up the kinds of the two arguments in the table and run the routine it names;
		// the result is left in st(0).
		call _trandisp2
		// Check it, and return.
		call withArguments
		pop ebx
		leave
		ret
	withArguments:
		// The check, a routine of its own. This entry says that the arguments are on the
		// stack.
		and byte ptr [ebp - 0x2c8], 0xfe
	checkResult:
		// Fast mathematics: no check.
		cmp dword ptr [__fastflag], 0
		jne done
		// By the kind of the result: 0 look for lost precision, 0xfe or 0xff look at its size,
		// anything else is an error.
		fst qword ptr [ebp - 0x2d0]
		mov al, byte ptr [ebp - 0x90]
		or al, al
		je lostPrecision
		cmp al, 0xff
		je checkSize
		cmp al, 0xfe
		je checkSize
		or al, al
		je done
		movsx eax, al
		mov dword ptr [ebp - 0x8e], eax
		jmp report
	lostPrecision:
		// Error 8, lost precision, if the program cares about it.
		mov ax, word ptr [ebp - 0xa4]
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		jne done
		fstsw ax
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		je done
		mov dword ptr [ebp - 0x8e], 8
		jmp report
	done:
		// Restore the program's floating-point settings.
		fldcw word ptr [ebp - 0xa4]
		wait
		ret
	checkSize:
		// The exponent bits of the result as a double: all clear too small, all set too large.
		mov ax, word ptr [ebp - 0x2ca]
		and ax, 0x7ff0
		or ax, ax
		je tooSmall
		cmp ax, 0x7ff0
		je tooLarge
		jmp lostPrecision
	tooSmall:
		// Error 4. Give the result with its exponent raised by 1,536; if it is too small even
		// then, zero.
		mov dword ptr [ebp - 0x8e], 4
		fld qword ptr [g_007bc058]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bc048]
		fstsw ax
		sahf
		jae report
		fmul qword ptr [g_007bc068]
		jmp report
	tooLarge:
		// Error 3. Give the result with its exponent lowered by 1,536; if it is too large even
		// then, infinity.
		mov dword ptr [ebp - 0x8e], 3
		fld qword ptr [g_007bc050]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bc040]
		fstsw ax
		sahf
		jbe report
		fmul qword ptr [g_007bc060]
	report:
		// Fill in the error record: the name of the function, then the arguments, one or two
		// as the table says.
		push esi
		push edi
		mov ebx, dword ptr [ebp - 0x94]
		inc ebx
		mov dword ptr [ebp - 0x8a], ebx
		test byte ptr [ebp - 0x2c8], 1
		jne argumentsKnown
		cld
		lea esi, [ebp + 8]
		lea edi, [ebp - 0x86]
		movsd
		movsd
		cmp byte ptr [ebx + 0xc], 1
		je argumentsKnown
		lea esi, [ebp + 0x10]
		lea edi, [ebp - 0x7e]
		movsd
		movsd
	argumentsKnown:
		// The result; then let the library handle the error (it may change the result), with
		// the number of the function from the table.
		fstp qword ptr [ebp - 0x76]
		lea eax, [ebp - 0x8e]
		lea ebx, [ebp - 0xa4]
		push ebx
		push eax
		mov ebx, dword ptr [ebp - 0x94]
		mov al, byte ptr [ebx + 0xe]
		movsx eax, al
		push eax
		call _87except
		add esp, 0xc
		pop edi
		pop esi
		fld qword ptr [ebp - 0x76]
		jmp done
	}
}

extern "C" void _fload();			// 0x0074092e

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs a mathematical function of one argument from its table: loads the argument,
//   calls the routine for its kind, checks the result and reports an error.
// In: edx is the table of the function; the return address and the function's double are on
//   the stack, as the function got them.
// Out: st(0) is the result.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp).
// Layout: calls the 73rd byte of _ctrandisp2 (0x0074077b), so it needs that function as the
//   original has it.
// Evidence: the compiler library's own symbol, __ctrandisp1: the code of 87cdisp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007408fb
void __cdecl _ctrandisp1()
{
	__asm
	{
		// A frame of 720 bytes, as that of _ctrandisp2.
		push ebp
		mov ebp, esp
		add esp, 0xfffffd30
		push ebx
		// Load the number on the x87 stack.
		push dword ptr [ebp + 0xc]
		push dword ptr [ebp + 8]
		call _fload
		add esp, 8
		// Keep the program's floating-point settings, and say that there is one number.
		fstcw word ptr [ebp - 0xa4]
		and byte ptr [ebp - 0x2c8], 0xfd
		// Look up its kind in the table and run the routine it names.
		call _trandisp1
		// Check the result with the second half of _ctrandisp2, and return.
		call _ctrandisp2 + 72
		pop ebx
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Loads a double, also an infinity or not a number, without raising an error.
// In: the double, on the stack (the normal C convention).
// Out: st(0) is the number.
// Changes: eax and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp, atan2).
// Evidence: the compiler library's own symbol, __fload: the code of 87cdisp.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0074092e
void __cdecl _fload()
{
	__asm
	{
		push ebp
		mov ebp, esp
		add esp, -0xc
		push ebx
		// The exponent bits of the double. All set means an infinity or not a number.
		mov ax, word ptr [ebp + 0xe]
		mov bx, ax
		and ax, 0x7ff0
		cmp ax, 0x7ff0
		jne ordinary
		// Build the same value in the 10-byte form, without raising an error, and load that.
		or bx, 0x7fff
		mov word ptr [ebp - 2], bx
		mov eax, dword ptr [ebp + 0xc]
		mov ebx, dword ptr [ebp + 8]
		shld eax, ebx, 0xb
		mov dword ptr [ebp - 6], eax
		mov dword ptr [ebp - 0xa], ebx
		fld tbyte ptr [ebp - 0xa]
		jmp done
	ordinary:
		// An ordinary number: load it.
		fld qword ptr [ebp + 8]
	done:
		pop ebx
		leave
		ret
	}
}

// FUNCTION: STARFLEETOP 0x0074096a
int fn_0074096a( int fd, void* buffer, unsigned int count )
{
	if ( (unsigned int)fd < (unsigned int)g_00c81b20 &&
		( g_00c81a20[fd >> 5][fd & 31].field_04 & 1 ) )
	{
		fn_00746cc2( fd );
		int result = fn_007409cf( fd, buffer, count );
		fn_00746d21( fd );
		return result;
	}
	errno = EBADF;
	*fn_00737762() = 0;
	return -1;
}

// FUNCTION: STARFLEETOP 0x007409cf
int fn_007409cf( int fd, void* buffer, unsigned int count )
{
	char next;
	char* src;
	int total = 0;
	char* dest = (char*)buffer;
	if ( !count || ( g_00c81a20[fd >> 5][fd & 31].field_04 & 2 ) )
		return 0;

	if ( ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x48 ) &&
		g_00c81a20[fd >> 5][fd & 31].field_05 != '\n' )
	{
		*dest++ = g_00c81a20[fd >> 5][fd & 31].field_05;
		--count;
		++total;
		g_00c81a20[fd >> 5][fd & 31].field_05 = '\n';
	}

	DWORD received;
	if ( !ReadFile( g_00c81a20[fd >> 5][fd & 31].field_00, dest, count, &received, 0 ) )
	{
		DWORD error = GetLastError();
		if ( error == ERROR_ACCESS_DENIED )
		{
			errno = EBADF;
			*fn_00737762() = error;
		}
		else if ( error == ERROR_BROKEN_PIPE )
			return 0;
		else
			fn_007376e6( error );
		return -1;
	}

	total += received;
	if ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x80 )
	{
		if ( received && *(char*)buffer == '\n' )
			g_00c81a20[fd >> 5][fd & 31].field_04 |= 4;
		else
			g_00c81a20[fd >> 5][fd & 31].field_04 &= ~4;

		src = dest = (char*)buffer;
		char* end = src + total;
		while ( src < end )
		{
			if ( *src == 0x1a )
			{
				if ( !( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x40 ) )
					g_00c81a20[fd >> 5][fd & 31].field_04 |= 2;
				break;
			}
			if ( *src != '\r' )
				*dest++ = *src++;
			else if ( src < end - 1 )
			{
				if ( src[1] == '\n' )
				{
					src += 2;
					*dest++ = '\n';
				}
				else
				{
					*dest++ = '\r';
					++src;
				}
			}
			else
			{
				++src;
				if ( ( !ReadFile( g_00c81a20[fd >> 5][fd & 31].field_00, &next, 1, &received, 0 ) &&
					GetLastError() ) || !received )
					*dest++ = '\r';
				else if ( g_00c81a20[fd >> 5][fd & 31].field_04 & 0x48 )
				{
					if ( next == '\n' )
						*dest++ = '\n';
					else
					{
						*dest++ = '\r';
						g_00c81a20[fd >> 5][fd & 31].field_05 = next;
					}
				}
				else if ( dest == buffer && next == '\n' )
					*dest++ = '\n';
				else
				{
					fn_0073c826( fd, -1, 1 );
					if ( next != '\n' )
						*dest++ = '\r';
				}
			}
		}
		total = dest - (char*)buffer;
	}
	return total;
}

// FUNCTION: STARFLEETOP 0x00740ba8
void fn_00740ba8()
{
	fn_00740ba8_File* entry = (fn_00740ba8_File*)malloc( 32 * sizeof( fn_00740ba8_File ) );
	if ( !entry )
		_amsg_exit( 27 );
	g_00c81a20[0] = entry;
	g_00c81b20 = 32;
	for ( ; entry < g_00c81a20[0] + 32; ++entry )
	{
		entry->field_04 = 0;
		entry->field_00 = INVALID_HANDLE_VALUE;
		entry->field_08 = 0;
		entry->field_05 = '\n';
	}

	STARTUPINFOA info;
	GetStartupInfoA( &info );
	if ( info.cbReserved2 && info.lpReserved2 )
	{
		int count = *(int*)info.lpReserved2;
		unsigned char* flags = info.lpReserved2 + sizeof( int );
		HANDLE* handles = (HANDLE*)( flags + count );
		if ( count >= 2048 )
			count = 2048;
		for ( int block = 1; g_00c81b20 < count; ++block )
		{
			entry = (fn_00740ba8_File*)malloc( 32 * sizeof( fn_00740ba8_File ) );
			if ( !entry )
			{
				count = g_00c81b20;
				break;
			}
			g_00c81a20[block] = entry;
			g_00c81b20 += 32;
			for ( ; entry < g_00c81a20[block] + 32; ++entry )
			{
				entry->field_04 = 0;
				entry->field_00 = INVALID_HANDLE_VALUE;
				entry->field_08 = 0;
				entry->field_05 = '\n';
			}
		}
		for ( int fd = 0; fd < count; ++fd, ++handles, ++flags )
		{
			if ( *handles != INVALID_HANDLE_VALUE && ( *flags & 1 ) &&
				( ( *flags & 8 ) || GetFileType( *handles ) != FILE_TYPE_UNKNOWN ) )
			{
				entry = &g_00c81a20[fd >> 5][fd & 31];
				entry->field_00 = *handles;
				entry->field_04 = *flags;
			}
		}
	}

	for ( int index = 0; index < 3; ++index )
	{
		entry = &g_00c81a20[0][index];
		if ( entry->field_00 == INVALID_HANDLE_VALUE )
		{
			entry->field_04 = 0x81;
			HANDLE handle = GetStdHandle( index == 0 ? STD_INPUT_HANDLE :
				index == 1 ? STD_OUTPUT_HANDLE : STD_ERROR_HANDLE );
			DWORD type;
			if ( handle == INVALID_HANDLE_VALUE || ( type = GetFileType( handle ) ) == FILE_TYPE_UNKNOWN )
				entry->field_04 |= 0x40;
			else
			{
				entry->field_00 = handle;
				if ( ( type & 0xff ) == FILE_TYPE_CHAR )
					entry->field_04 |= 0x40;
				else if ( ( type & 0xff ) == FILE_TYPE_PIPE )
					entry->field_04 |= 8;
			}
		}
		else
			entry->field_04 |= 0x80;
	}
	SetHandleCount( g_00c81b20 );
}

// FUNCTION: STARFLEETOP 0x00740d64
void fn_00740d64()
{
	if ( !g_00c800b8 )
	{
		fn_0073b130( 11 );
		if ( !g_00c800b8 )
		{
			fn_00740d92();
			++g_00c800b8;
		}
		fn_0073b191( 11 );
	}
}

// FUNCTION: STARFLEETOP 0x00740d92
void fn_00740d92()
{
	BOOL substituted;
	int negative = 0;
	fn_0073b130( 12 );
	g_00c80000 = 0;
	g_0088f678 = g_0088f688 = -1;
	char* zone = fn_00749da2( "TZ" );
	if ( !zone )
	{
		fn_0073b191( 12 );
		if ( GetTimeZoneInformation( &g_00c80008 ) != TIME_ZONE_ID_INVALID )
		{
			g_00c80000 = 1;
			g_0088f5e4 = g_00c80008.Bias * 60;
			if ( g_00c80008.StandardDate.wMonth )
				g_0088f5e4 += g_00c80008.StandardBias * 60;
			if ( g_00c80008.DaylightDate.wMonth && g_00c80008.DaylightBias )
			{
				g_0088f5e8 = 1;
				g_0088f5ec = ( g_00c80008.DaylightBias - g_00c80008.StandardBias ) * 60;
			}
			else
			{
				g_0088f5e8 = 0;
				g_0088f5ec = 0;
			}

			if ( WideCharToMultiByte( g_00c7ffec, WC_COMPOSITECHECK | WC_SEPCHARS,
				g_00c80008.StandardName, -1, g_0088f670[0], 63, 0, &substituted ) && !substituted )
				g_0088f670[0][63] = 0;
			else
				g_0088f670[0][0] = 0;
			if ( WideCharToMultiByte( g_00c7ffec, WC_COMPOSITECHECK | WC_SEPCHARS,
				g_00c80008.DaylightName, -1, g_0088f670[1], 63, 0, &substituted ) && !substituted )
				g_0088f670[1][63] = 0;
			else
				g_0088f670[1][0] = 0;
		}
		return;
	}

	if ( !*zone || ( g_00c800b4 && !strcmp( zone, g_00c800b4 ) ) )
	{
		fn_0073b191( 12 );
		return;
	}
	free( g_00c800b4 );
	g_00c800b4 = (char*)malloc( strlen( zone ) + 1 );
	if ( !g_00c800b4 )
	{
		fn_0073b191( 12 );
		return;
	}
	fn_007364c0( g_00c800b4, zone );
	fn_0073b191( 12 );

	strncpy( g_0088f670[0], zone, 3 );
	g_0088f670[0][3] = 0;
	zone += 3;
	if ( *zone == '-' )
	{
		negative = 1;
		++zone;
	}
	g_0088f5e4 = fn_0073641f( zone ) * 3600;
	while ( *zone == '+' || ( *zone >= '0' && *zone <= '9' ) )
		++zone;
	if ( *zone == ':' )
	{
		g_0088f5e4 += fn_0073641f( ++zone ) * 60;
		while ( *zone >= '0' && *zone <= '9' )
			++zone;
		if ( *zone == ':' )
		{
			g_0088f5e4 += fn_0073641f( ++zone );
			while ( *zone >= '0' && *zone <= '9' )
				++zone;
		}
	}
	if ( negative )
		g_0088f5e4 = -g_0088f5e4;
	g_0088f5e8 = *zone;
	if ( g_0088f5e8 )
	{
		strncpy( g_0088f670[1], zone, 3 );
		g_0088f670[1][3] = 0;
	}
	else
		g_0088f670[1][0] = 0;
}
