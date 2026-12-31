// Unit:      unsorted/fn_0073E000.cpp
// Functions: 0x0073e046 to 0x0073eef6, 36 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>
#include <stdlib.h>

int fn_00746a39(int fd);
extern int g_00c7fee0;
extern char* g_00c7ffc0[2];


extern "C" unsigned char _indefinite[];	// 0x0088f170

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Gives "not a number" as the result of the mathematical function at work, in place of
//   its two arguments, and marks it as an error.
// In: two numbers in st(0) and st(1); the frame of the shared routine (_ctrandisp1,
//   _ctrandisp2 or one of the _cintrindisp routines) through ebp.
// Out: st(0) is "not a number", in place of both; the kind of the result, at 0x90 below ebp,
//   is 1 if it was 0 or less; the flags say whether cl is zero.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp, atan2).
// Layout: has no return of its own: it runs on into _rttosnpopde (0x0073e059), or jumps into
//   it by a short distance. It works only with that function directly after it.
// Evidence: the compiler library's own symbol, __rtindfpop: the code of 87disp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e046
void __cdecl _rtindfpop()
{
	__asm
	{
		// Drop two numbers. An entry of its own, _rtindfnpop (0x0073e048), drops only one.
		fstp st(0)
		fstp st(0)
		// The result is "not a number".
		fld tbyte ptr [_indefinite]
		// Unless the kind of the result already says something, go on into _rttosnpopde, which
		// sets it to 1, outside the domain; else to its last two instructions.
		cmp byte ptr [ebp - 0x90], 0
		_emit 0x7f		// jg to 0x0073e060
		_emit 0x07
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Marks the result of the mathematical function at work as an error, "argument outside
//   the domain", and leaves the number itself alone.
// In: the frame of the shared routine (_ctrandisp1, _ctrandisp2 or one of the _cintrindisp
//   routines) through ebp.
// Out: the kind of the result at 0x90 below ebp is 1; the flags say whether cl is zero.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (exp, atan2).
// Evidence: the compiler library's own symbol, __rttosnpopde: the code of 87disp.obj in
//   LIBCMT.LIB is the code here.
// Note: _rtindfpop (0x0073e046) runs on into its last two instructions, and the code at
//   0x007401f5 would jump to its start; both only for mathematics that a port replaces.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e059
void __cdecl _rttosnpopde()
{
	__asm
	{
		// The kind of the result: 1, outside the domain.
		mov byte ptr [ebp - 0x90], 1
		or cl, cl
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Changes the sign of the number on top of the floating-point stack, if cl says so.
// In: cl is 0 to keep the sign; st(0) is the number.
// Out: st(0) is the number, its sign changed if cl was not 0.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (atan2).
// Evidence: the compiler library's own symbol, __rtchsifneg: the code of 87disp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e063
void __cdecl _rtchsifneg()
{
	__asm
	{
		or cl, cl
		je done
		fchs
	done:
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes 2 to the power x.
// In: st(0) is x.
// Out: st(0) is the result.
// Changes: the flags of the floating-point unit.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (pow).
// Evidence: the compiler library's own symbol, __twoToTOS: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e070
void __cdecl _twoToTOS()
{
	__asm
	{
		// Split x into the nearest whole number and what is left.
		fld st(0)
		frndint
		fsubr st(1), st(0)
		fxch st(1)
		// 2 to the power of what is left; the instruction gives it less 1, so add the 1.
		fchs
		f2xm1
		fld1
		faddp st(1), st(0)
		// Multiply by 2 to the power of the whole number, and drop that number.
		fscale
		fstp st(1)
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Loads the usual floating-point settings (no traps, round to nearest), but keeps the
//   precision the program chose.
// In: the old settings, two bytes, 4 bytes above the stack pointer (the top of the caller's
//   stack).
// Out: the new settings are in the floating-point unit. The old ones stay where they were.
// Changes: edx and the flags, and the two bytes above the old settings.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (asin, sqrt, pow).
// Evidence: the compiler library's own symbol, __load_CW: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e085
void __cdecl _load_CW()
{
	__asm
	{
		// Take the precision bits of the old settings; everything else as usual: no traps,
		// round to nearest.
		mov edx, dword ptr [esp + 4]
		and edx, 0x300
		or edx, 0x7f
		// Load them, through the upper half of the same place on the stack.
		mov word ptr [esp + 6], dx
		fldcw word ptr [esp + 6]
		ret
	}
}

extern double g_007bbec0;				// 1.0

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Turns "not a number" into the kind that raises no further errors, and says which kind
//   it was.
// In: st(0) is the "not a number"; eax is the upper half of it as a double.
// Out: st(0) is the quiet "not a number"; eax is 7 if it already was that, 1 if not.
// Changes: eax and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (sin, cos, tan, asin, atan, sqrt, log10).
// Evidence: the compiler library's own symbol, __convertTOStoQNaN: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e09c
void __cdecl _convertTOStoQNaN()
{
	__asm
	{
		// Is it the "quiet" kind, which passes through calculations without an error?
		test eax, 0x80000
		je signalling
		mov eax, 7
		ret
	signalling:
		// No: add 1, which gives the quiet kind.
		fadd qword ptr [g_007bbec0]
		mov eax, 1
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Loads a double, and says whether it is an infinity or not a number.
// In: edx is the address of the double.
// Out: st(0) is the number. The zero flag is set if it is an infinity or not a number, and
//   eax is then the upper half of the double.
// Changes: eax, ecx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (sin, cos, tan, asin, atan, sqrt, log10, pow).
// Evidence: the compiler library's own symbol, __fload_withFB: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e0b5
void __cdecl _fload_withFB()
{
	__asm
	{
		// The exponent bits of the double, from its upper half. All set means an infinity or
		// not a number.
		mov eax, dword ptr [edx + 4]
		and eax, 0x7ff00000
		cmp eax, 0x7ff00000
		je special
		// An ordinary number: load it.
		fld qword ptr [edx]
		ret
	special:
		// Build the same value in the 10-byte form, without raising an error, and load that.
		mov eax, dword ptr [edx + 4]
		sub esp, 0xa
		or eax, 0x7fff0000
		mov dword ptr [esp + 6], eax
		mov eax, dword ptr [edx + 4]
		mov ecx, dword ptr [edx]
		shld eax, ecx, 0xb
		shl ecx, 0xb
		mov dword ptr [esp + 4], eax
		mov dword ptr [esp], ecx
		fld tbyte ptr [esp]
		add esp, 0xa
		// The zero flag is set, and eax is the upper half of the double.
		test eax, 0
		mov eax, dword ptr [edx + 4]
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Says whether a double is an infinity or not a number.
// In: the double, 4 bytes above the stack pointer.
// Out: the zero flag is set if it is an infinity or not a number, and eax is then the upper
//   half of the double; otherwise eax is its exponent bits.
// Changes: eax and the flags.
// Uses: x86.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Evidence: the compiler library's own symbol, __checkTOS_withFB: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e0f8
void __cdecl _checkTOS_withFB()
{
	__asm
	{
		// The upper half of the double; its exponent bits alone.
		mov eax, dword ptr [esp + 8]
		and eax, 0x7ff00000
		cmp eax, 0x7ff00000
		je special
		ret
	special:
		// All set: an infinity or not a number. Give back the whole upper half.
		mov eax, dword ptr [esp + 8]
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Ends a mathematical function without checking its result: restores the floating-point
//   settings and returns to the function's own caller.
// In: the old settings on top of the stack, the return address above them.
// Out: st(0), the result, unchanged.
// Changes: edx and the flags; the settings are taken off the stack.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (sin, cos, tan, asin, atan, sqrt, log10, pow).
// Evidence: the compiler library's own symbol, __fast_exit: the code of common.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x0073e10e): the function list has no row for it, so nothing can be
// claimed at this address yet. With a row of 13 bytes it is exact.
extern "C" __declspec(naked)
void __cdecl _fast_exit()
{
	__asm
	{
		// Put back the floating-point settings the function found, if they were not the usual
		// ones.
		cmp word ptr [esp], 0x27f
		je done
		fldcw word ptr [esp]
	done:
		pop edx
		ret
	}
}

extern "C" void _startOneArgErrorHandling();	// 0x0073e217

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Ends a mathematical function: reports lost precision if the program asks for it,
//   restores the floating-point settings and returns to the function's own caller.
// In: st(0) is the result; edx is the number of the function and ecx its name; the old
//   settings are on top of the stack, the return address and the function's argument above
//   them.
// Out: st(0) is the result.
// Changes: eax, ecx, edx and the flags; the settings are taken off the stack.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (sin, cos, tan, asin, atan, sqrt, log10).
// Evidence: the compiler library's own symbol, __math_exit: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e11b
void __cdecl _math_exit()
{
	__asm
	{
		// The settings the function found. The usual ones (0x27f)? Then nothing is left to do.
		mov ax, word ptr [esp]
		cmp ax, 0x27f
		je done
		// Does the program ignore lost precision, or was none lost?
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		je restore
		fstsw ax
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		je restore
		// Error 8, lost precision.
		mov eax, 8
		call _startOneArgErrorHandling
		pop edx
		ret
	restore:
		// Put the settings back, take them off the stack and return.
		fldcw word ptr [esp]
	done:
		pop edx
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Ends a mathematical function whose result may be too large but not too small.
// In: as _check_range_exit.
// Out: as _check_range_exit.
// Changes: as _check_range_exit.
// Uses: x86, x87.
// Replace with: nothing. Nothing in this game reaches it: the library's code came with it.
// Layout: jumps by a short distance into _check_range_exit (0x0073e159). The two bytes fit
//   only with that function 20 bytes after the start of this one.
// Evidence: the compiler library's own symbol, __check_overflow_exit: the code of common.obj
//   in LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e145
void __cdecl _check_overflow_exit()
{
	__asm
	{
		// Store the result as a double and take its exponent bits.
		sub esp, 8
		fst qword ptr [esp]
		mov eax, dword ptr [esp + 4]
		add esp, 8
		and eax, 0x7ff00000
		// Go on inside _check_range_exit, past its own copy of these steps and its test for a
		// result too small.
		_emit 0xeb		// jmp to 0x0073e16d
		_emit 0x14
	}
}

extern "C" void _startOneArgErrorHandling();	// 0x0073e217
extern "C" void _startTwoArgErrorHandling();
extern double g_007bbed4;				// the largest double
extern double g_007bbedc;				// the smallest double with full precision
extern double g_007bbee4;				// -1536.0
extern double g_007bbeec;				// 1536.0
extern double g_007bbef4;				// infinity
extern double g_007bbefc;				// 0.0

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Ends a mathematical function: checks whether the result fits a double, reports it if
//   it does not, restores the floating-point settings and returns to the function's own
//   caller.
// In: st(0) is the result; edx is the number of the function and ecx its name; the old
//   settings are on top of the stack, the return address and the function's arguments above
//   them.
// Out: st(0) is the result, as the error report left it.
// Changes: eax, ecx, edx and the flags; the settings are taken off the stack.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (pow).
// Evidence: the compiler library's own symbol, __check_range_exit: the code of common.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e159
void __cdecl _check_range_exit()
{
	__asm
	{
		// Store the result as a double and take its exponent bits: all clear means too small,
		// all set too large.
		sub esp, 8
		fst qword ptr [esp]
		mov eax, dword ptr [esp + 4]
		add esp, 8
		and eax, 0x7ff00000
		je tooSmall
	notSmall:
		cmp eax, 0x7ff00000
		je tooLarge
		// In range. Unless the usual settings are in force, or the program ignores lost
		// precision, see whether precision was lost.
		mov ax, word ptr [esp]
		cmp ax, 0x27f
		je done
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		jne restore
		fstsw ax
		_emit 0x66		// and ax, 0x20
		_emit 0x83
		_emit 0xe0
		_emit 0x20
		je restore
		// Error 8, lost precision.
		mov eax, 8
	report:
		// Report the error in eax. Function 29 (0x1d) is pow, the only one here with two
		// arguments.
		cmp edx, 0x1d
		je twoArguments
		call _startOneArgErrorHandling
		pop edx
		ret
	twoArguments:
		call _startTwoArgErrorHandling
		pop edx
		ret
	restore:
		// Restore the program's floating-point settings and return.
		fldcw word ptr [esp]
	done:
		pop edx
		ret
	tooSmall:
		// Too small: error 4. Give the result with its exponent raised by 1,536; if it is too
		// small even then, zero.
		fld qword ptr [g_007bbeec]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bbedc]
		fstsw ax
		sahf
		mov eax, 4
		jae report
		fmul qword ptr [g_007bbefc]
		jmp report
	tooLarge:
		// Too large: error 3. Give the result with its exponent lowered by 1,536; if it is too
		// large even then, infinity.
		fld qword ptr [g_007bbee4]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bbed4]
		fstsw ax
		sahf
		mov eax, 3
		jbe report
		fmul qword ptr [g_007bbef4]
		jmp report
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Reports an error of a mathematical function that has two arguments. It fills in the
//   second one and leaves the rest to _startOneArgErrorHandling.
// In: eax is the kind of error; edx the number of the function and ecx its name; the
//   function's return address and arguments are on the stack.
// Out: st(0) is the result to give.
// Changes: eax, ecx, edx and the flags.
// Uses: x86.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (pow).
// Layout: jumps by a short distance into _startOneArgErrorHandling (0x0073e217). The two
//   bytes fit only with that function straight after this one.
// Evidence: the compiler library's own symbol, __startTwoArgErrorHandling: the code of
//   genexcep.obj in LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e200
void __cdecl _startTwoArgErrorHandling()
{
	__asm
	{
		// Room for the error record: the kind of error first, the second argument of the
		// function further on.
		push ebp
		mov ebp, esp
		add esp, -0x20
		mov dword ptr [ebp - 0x20], eax
		mov eax, dword ptr [ebp + 0x18]
		mov dword ptr [ebp - 0x10], eax
		mov eax, dword ptr [ebp + 0x1c]
		mov dword ptr [ebp - 0xc], eax
		// The rest is the same as for one argument.
		_emit 0xeb		// jmp to 0x0073e220
		_emit 0x09
	}
}

extern "C" void _87except();	// 0x00747512

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Reports an error of a mathematical function with one argument: fills in a record and
//   hands it to _87except (0x00747512), which may call the program's own error handler.
// In: eax is the error; edx the number of the function, ecx its name; st(0) is the result;
//   the settings, the return address and the argument are above the stack pointer.
// Out: st(0) is the result, as the report left it.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing of its own. Only the library's mathematical functions reach it, and
//   it goes away when they are replaced (sin, cos, tan, asin, atan, sqrt, log10, pow).
// Layout: _startTwoArgErrorHandling jumps into it by a short distance, so it must stay 23
//   bytes after the start of that function.
// Evidence: the compiler library's own symbol, __startOneArgErrorHandling: the code of
//   genexcep.obj in LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073e217
void __cdecl _startOneArgErrorHandling()
{
	__asm
	{
		// A record of 32 bytes: the error, the name of the function, its argument, the result.
		push ebp
		mov ebp, esp
		add esp, -0x20
		mov dword ptr [ebp - 0x20], eax
		// _startTwoArgErrorHandling (0x0073e200) joins here, with its second argument already
		// in the record.
		fstp qword ptr [ebp - 8]
		mov dword ptr [ebp - 0x1c], ecx
		mov eax, dword ptr [ebp + 0x10]
		mov ecx, dword ptr [ebp + 0x14]
		mov dword ptr [ebp - 0x18], eax
		mov dword ptr [ebp - 0x14], ecx
		// Call the C routine that reports it, with the number of the function, the record and
		// the settings.
		lea eax, [ebp + 8]
		lea ecx, [ebp - 0x20]
		push eax
		push ecx
		push edx
		call _87except
		add esp, 0xc
		// It may have changed the result: load it. Put back the floating-point settings,
		// unless they are the usual ones.
		fld qword ptr [ebp - 8]
		cmp word ptr [ebp + 8], 0x27f
		_emit 0x74		// je to 0x0073e251
		_emit 0x03
		fldcw word ptr [ebp + 8]
		leave
		ret
	}
}

// HYPOTHESIS: temporarily buffer terminal output on stdout and stderr.
// 0x0073e2e0 removes the temporary buffer after the formatted write.
// FUNCTION: STARFLEETOP 0x0073e253
int fn_0073e253(FILE* stream)
{
	if (!fn_00746a39(stream->_file))
		return 0;
	int index;
	if (stream == stdout)
		index = 0;
	else if (stream == stderr)
		index = 1;
	else
		return 0;
	++g_00c7fee0;
	if (stream->_flag & 0x10c)
		return 0;
	if (!g_00c7ffc0[index] && !(g_00c7ffc0[index] = (char*)malloc(4096)))
	{
		stream->_ptr = stream->_base = (char*)&stream->_charbuf;
		stream->_cnt = stream->_bufsiz = 2;
	}
	else
	{
		stream->_ptr = stream->_base = g_00c7ffc0[index];
		stream->_cnt = stream->_bufsiz = 4096;
	}
	stream->_flag |= 0x1102;
	return 1;
}

int fn_00736d20(FILE* stream);

// HYPOTHESIS: 0x1000 marks a temporary buffer installed by 0x0073e253.
// FUNCTION: STARFLEETOP 0x0073e2e0
void fn_0073e2e0(int temporary, FILE* stream)
{
	if (temporary && (stream->_flag & 0x1000))
	{
		fn_00736d20(stream);
		stream->_flag &= ~0x1100;
		stream->_bufsiz = 0;
		stream->_ptr = 0;
		stream->_base = 0;
	}
}

#include <fcntl.h>

extern int g_00c8023c;
int fn_007475f9(const char* name, int flags, int share, ...);

// HYPOTHESIS: parse an fopen mode, stopping at the first unrecognized
// or duplicate modifier. The shared open helper receives the file mode 0644.
// FUNCTION: STARFLEETOP 0x0073e30a
FILE* fn_0073e30a(const char* name, const char* mode, int share, FILE* stream)
{
	int flags;
	int state = g_00c8023c;
	int commit = 0;
	int access = 0;
	switch (*mode)
	{
	case 'r':
		flags = _O_RDONLY;
		state |= 1;
		break;
	case 'w':
		flags = _O_WRONLY | _O_CREAT | _O_TRUNC;
		state |= 2;
		break;
	case 'a':
		flags = _O_WRONLY | _O_CREAT | _O_APPEND;
		state |= 2;
		break;
	default:
		return 0;
	}
	int more = 1;
	while (*++mode && more)
	{
		switch (*mode)
		{
		case '+':
			if (flags & _O_RDWR)
				more = 0;
			else
			{
				flags = (flags & ~_O_WRONLY) | _O_RDWR;
				state = (state & ~3) | 0x80;
			}
			break;
		case 't':
			if (flags & (_O_BINARY | _O_TEXT))
				more = 0;
			else
				flags |= _O_TEXT;
			break;
		case 'b':
			if (flags & (_O_BINARY | _O_TEXT))
				more = 0;
			else
				flags |= _O_BINARY;
			break;
		case 'c':
			if (commit)
				more = 0;
			else
			{
				commit = 1;
				state |= 0x4000;
			}
			break;
		case 'n':
			if (commit)
				more = 0;
			else
			{
				commit = 1;
				state &= ~0x4000;
			}
			break;
		case 'S':
			if (access)
				more = 0;
			else
			{
				access = 1;
				flags |= _O_SEQUENTIAL;
			}
			break;
		case 'R':
			if (access)
				more = 0;
			else
			{
				access = 1;
				flags |= _O_RANDOM;
			}
			break;
		case 'T':
			if (flags & _O_SHORT_LIVED)
				more = 0;
			else
				flags |= _O_SHORT_LIVED;
			break;
		case 'D':
			if (flags & _O_TEMPORARY)
				more = 0;
			else
				flags |= _O_TEMPORARY;
			break;
		default:
			more = 0;
		}
	}
	int fd = fn_007475f9(name, flags, share, 0644);
	if (fd < 0)
		return 0;
	++g_00c7fee0;
	stream->_flag = state;
	stream->_cnt = 0;
	stream->_ptr = 0;
	stream->_base = 0;
	stream->_tmpfname = 0;
	stream->_file = fd;
	return stream;
}

#include <windows.h>

extern FILE** g_00c81d60;
extern int g_00c82d80;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0073aa1e(int index, FILE* stream);
void fn_0073aa70(int index, FILE* stream);

// HYPOTHESIS: 0x00738166 needs a locked FILE. New entries carry their
// own critical section directly after the 32-byte stream.
// FUNCTION: STARFLEETOP 0x0073e47a
FILE* fn_0073e47a()
{
	FILE* stream = 0;
	fn_0073b130(2);
	for (int i = 0; i < g_00c82d80; ++i)
	{
		if (g_00c81d60[i])
		{
			if (!(g_00c81d60[i]->_flag & 0x83))
			{
				fn_0073aa1e(i, g_00c81d60[i]);
				if (g_00c81d60[i]->_flag & 0x83)
				{
					fn_0073aa70(i, g_00c81d60[i]);
					continue;
				}
				stream = g_00c81d60[i];
				break;
			}
		}
		else
		{
			g_00c81d60[i] = (FILE*)malloc(sizeof(FILE) + sizeof(CRITICAL_SECTION));
			if (g_00c81d60[i])
			{
				InitializeCriticalSection((CRITICAL_SECTION*)(g_00c81d60[i] + 1));
				EnterCriticalSection((CRITICAL_SECTION*)(g_00c81d60[i] + 1));
				stream = g_00c81d60[i];
			}
			break;
		}
	}
	if (stream)
	{
		stream->_file = -1;
		stream->_cnt = 0;
		stream->_flag = 0;
		stream->_base = 0;
		stream->_ptr = 0;
		stream->_tmpfname = 0;
	}
	fn_0073b191(2);
	return stream;
}

#include <string.h>

// HYPOTHESIS: the table at 0x0088f2b0 has a 12-byte stride. The first
// word addresses a category name, the second its locale string, and
// the final word the initializer called at 0x0073e859.
struct fn_0073e788_Category
{
	const char* field_0;
	char* field_4;
	int (__cdecl *field_8)();
};

extern fn_0073e788_Category g_0088f2b0[];
extern int g_00c81d48;
extern volatile long g_00c81d4c;
char* fn_007484d0(const char* text, const char* delimiters);
char* fn_0073e95c(const char* spec, char* out, unsigned short* ids, unsigned int* page, int category);
char* fn_0073e788(int category, const char* spec);
char* fn_0073e8a3();

// HYPOTHESIS: a category of zero selects the whole locale. A malformed
// LC_* list unlocks early. Successful list changes query the collector.
// FUNCTION: STARFLEETOP 0x0073e542
char* fn_0073e542(int category, const char* spec)
{
	if (category < 0 || category > 5)
		return 0;
	fn_0073b130(19);
	++g_00c81d48;
	while (g_00c81d4c)
		Sleep(1);
	char* result;
	if (category)
		result = spec ? fn_0073e788(category, spec) : g_0088f2b0[category].field_4;
	else
	{
		char name[132];
		int complete = 1;
		int count = 0;
		if (spec)
		{
			if (spec[0] == 'L' && spec[1] == 'C' && spec[2] == '_')
			{
				const char* cursor = spec;
				do
				{
					char* value = fn_007484d0(cursor, "=;");
					size_t namelen;
					if (!value || !(namelen = value - cursor) || *value == ';')
					{
						fn_0073b191(19);
						--g_00c81d48;
						return 0;
					}
					int i;
					for (i = 1; i <= 5; ++i)
						if (!strncmp(g_0088f2b0[i].field_0, cursor, namelen) &&
							namelen == strlen(g_0088f2b0[i].field_0))
							break;
					++value;
					size_t length = strcspn(value, ";");
					if (!length && *value != ';')
					{
						fn_0073b191(19);
						--g_00c81d48;
						return 0;
					}
					if (i <= 5)
					{
						strncpy(name, value, length);
						name[length] = 0;
						if (fn_0073e788(i, name))
							++count;
					}
					cursor = value + length;
				} while (*cursor && *++cursor);
				if (!count)
					result = 0;
				else
					result = fn_0073e8a3();
			}
			else if ((result = fn_0073e95c(spec, name, 0, 0, 0)) != 0)
			{
				for (int i = 0; i <= 5; ++i)
				{
					if (!i)
						continue;
					if (!strcmp(name, g_0088f2b0[i].field_4) || fn_0073e788(i, name))
						++count;
					else
						complete = 0;
				}
				if (complete)
				{
					result = fn_0073e8a3();
					free(g_0088f2b0[0].field_4);
					g_0088f2b0[0].field_4 = 0;
				}
				else if (!count)
					result = 0;
				else
					result = fn_0073e8a3();
			}
		}
		else
			result = fn_0073e8a3();
	}
	fn_0073b191(19);
	--g_00c81d48;
	return result;
}

extern char g_0088f1a0[];
extern unsigned long g_00c7ffd4[];
extern unsigned short g_00c8025c[][3];
extern unsigned int g_00c7ffec;
extern unsigned int g_00c7fff0;

// HYPOTHESIS: the old six-byte ID is saved on entry. The failure arm
// restores the name, handle and character page, but does not copy it back.
// FUNCTION: STARFLEETOP 0x0073e788
char* fn_0073e788(int category, const char* spec)
{
	char name[132];
	unsigned short ids[3];
	unsigned int page;
	if (!fn_0073e95c(spec, name, ids, &page, category))
		return 0;
	char* value = (char*)malloc(strlen(name) + 1);
	if (!value)
		return 0;
	char* previous = g_0088f2b0[category].field_4;
	unsigned long oldHandle = g_00c7ffd4[category];
	unsigned short oldIds[3];
	memcpy(oldIds, g_00c8025c[category], 6);
	unsigned int oldPage = g_00c7ffec;
	g_0088f2b0[category].field_4 = strcpy(value, name);
	g_00c7ffd4[category] = ids[0];
	memcpy(g_00c8025c[category], ids, 6);
	if (category == 2)
		g_00c7ffec = page;
	if (category == 1)
		g_00c7fff0 = page;
	if (g_0088f2b0[category].field_8())
	{
		g_0088f2b0[category].field_4 = previous;
		free(value);
		g_00c7ffd4[category] = oldHandle;
		g_00c7ffec = oldPage;
		return 0;
	}
	if (previous != g_0088f1a0)
		free(previous);
	return g_0088f2b0[category].field_4;
}

extern char g_0088f228[];
extern char g_0088f1a4[];
extern unsigned short g_00c7ffc8[3];
extern unsigned int g_00c7ffd0;
int fn_0073ea9c(char* out, const char* spec);
int fn_0074850a(const char* in, unsigned short* ids, char* out);
void fn_0073eb68(char* out, const char* parts);

void fn_0073ea77(char* dest, int count, ...);

// HYPOTHESIS: six three-word category entries start at 0x0088f2b0.
// The second word of LC_ALL holds temporary storage. Each later entry
// begins with a verified LC_* name and the address of its locale string.
// FUNCTION: STARFLEETOP 0x0073e8a3
char* fn_0073e8a3()
{
	int same = 1;
	if (!g_0088f2b0[0].field_4)
		g_0088f2b0[0].field_4 = (char*)malloc(849);
	*g_0088f2b0[0].field_4 = 0;
	fn_0073ea77(g_0088f2b0[0].field_4, 3, g_0088f2b0[1].field_0, "=", g_0088f2b0[1].field_4);
	char* const* last = &g_0088f2b0[1].field_4;
	for (int i = 1; i < 5; )
	{
		strcat(g_0088f2b0[0].field_4, ";");
		++i;
		if (strcmp(*last, g_0088f2b0[i].field_4))
			same = 0;
		last = &g_0088f2b0[i].field_4;
		fn_0073ea77(g_0088f2b0[0].field_4, 3, g_0088f2b0[i].field_0, "=", *last);
	}
	if (!same)
		return g_0088f2b0[0].field_4;
	free(g_0088f2b0[0].field_4);
	g_0088f2b0[0].field_4 = 0;
	return g_0088f2b0[2].field_4;
}

// HYPOTHESIS: the last parameter supplied by both callers is unused.
// A successful expansion caches the spelling and its canonical form.
// FUNCTION: STARFLEETOP 0x0073e95c
char* fn_0073e95c(const char* spec, char* out, unsigned short* ids, unsigned int* page, int)
{
	if (!spec)
		return 0;
	if (spec[0] == 'C' && !spec[1])
	{
		out[0] = 'C';
		out[1] = 0;
		if (ids)
		{
			ids[0] = 0;
			ids[1] = 0;
			ids[2] = 0;
		}
		if (page)
			*page = 0;
		return out;
	}
	if (strcmp(g_0088f228, spec) && strcmp(g_0088f1a4, spec))
	{
		char parts[136];
		if (fn_0073ea9c(parts, spec))
			return 0;
		if (!fn_0074850a(parts, g_00c7ffc8, parts))
			return 0;
		g_00c7ffd0 = g_00c7ffc8[2];
		fn_0073eb68(g_0088f228, parts);
		if (*spec)
			strcpy(g_0088f1a4, spec);
		else
			strcpy(g_0088f1a4, g_0088f228);
	}
	if (ids)
		memcpy(ids, g_00c7ffc8, 6);
	if (page)
		memcpy(page, &g_00c7ffd0, 4);
	strcpy(out, g_0088f228);
	return g_0088f228;
}

#include <stdarg.h>

void fn_007364d0(char* dest, const char* source);

// The initializer of the first locale category in the table at 0x0088f2b0: nothing to do.
// FUNCTION: STARFLEETOP 0x0073ea74
int fn_0073ea74()
{
	return 0;
}

// HYPOTHESIS: 0x0073e8a3 passes the number of source pointers to append.
// FUNCTION: STARFLEETOP 0x0073ea77
void fn_0073ea77(char* dest, int count, ...)
{
	va_list sources;
	va_start(sources, count);
	for (int i = count; i > 0; --i)
		fn_007364d0(dest, va_arg(sources, const char*));
	va_end(sources);
}

// HYPOTHESIS: 0x0073e95c uses a 136-byte result. Language starts at
// +0, country at +64 and the code page at +128.
// FUNCTION: STARFLEETOP 0x0073ea9c
int fn_0073ea9c(char* result, const char* text)
{
	memset(result, 0, 136);
	if (!*text)
		goto finished;
	if (*text == '.' && text[1])
	{
		strcpy(result + 128, text + 1);
finished:
		return 0;
	}
	for (int field = 0; ; ++field)
	{
		int length = strcspn(text, "_.,");
		if (!length)
			return -1;
		const char* next = text + length;
		char sep = *next;
		if (field == 0)
		{
			if (length >= 64 || sep == '.')
				return -1;
			strncpy(result, text, length);
		}
		else if (field == 1)
		{
			if (length >= 64 || sep == '_')
				return -1;
			strncpy(result + 64, text, length);
		}
		else if (field == 2)
		{
			if (sep && sep != ',')
				return -1;
			strncpy(result + 128, text, length);
		}
		else
			return -1;
		if (sep == ',' || !sep)
			return 0;
		text = next + 1;
	}
}

void fn_007364c0(char* dest, const char* source);

// HYPOTHESIS: language, country and code page start at offsets 0, 64 and 128.
// FUNCTION: STARFLEETOP 0x0073eb68
void fn_0073eb68(char* dest, const char* fields)
{
	fn_007364c0(dest, fields);
	if (fields[64])
		fn_0073ea77(dest, 2, "_", fields + 64);
	if (fields[128])
		fn_0073ea77(dest, 2, ".", fields + 128);
}

#include <malloc.h>

extern int g_00c7fff4;
extern char g_0090e434[];
unsigned int fn_0073eddf(const char* text, unsigned int limit);

// Maps a string for a locale through the wide API, or through the ANSI one where the system has no
// wide version. g_00c7fff4 remembers which: 1 wide, 2 ANSI.
// HYPOTHESIS: every byte agrees; only the name of the stack probe 0x007363f0 differs: _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x0073ebbb
int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int count, char* dest, int size, int page, int checked)
{
	if (g_00c7fff4 == 0)
	{
		if (LCMapStringW(0, LCMAP_LOWERCASE, L"", 1, 0, 0) != 0)
			g_00c7fff4 = 1;
		else if (LCMapStringA(0, LCMAP_LOWERCASE, g_0090e434, 1, 0, 0) != 0)
			g_00c7fff4 = 2;
		else
			return 0;
	}
	if (count > 0)
		count = fn_0073eddf(src, count);
	if (g_00c7fff4 == 2)
		return LCMapStringA(locale, flags, src, count, dest, size);
	if (g_00c7fff4 == 1)
	{
		// MATCH-ONLY: the original's frame has one word that nothing reads or writes; the unused
		// local gives it. The names and the order of the locals decide the order of their slots.
		int mapped = 0;
		wchar_t* wideInput;
		wchar_t* result;
		int inputSize;
		int outputSize;
		if (page == 0)
			page = g_00c7ffec;
		inputSize = MultiByteToWideChar(page, checked ? MB_PRECOMPOSED | MB_ERR_INVALID_CHARS : MB_PRECOMPOSED,
			src, count, 0, 0);
		if (inputSize == 0)
			return 0;
		__try
		{
			wideInput = (wchar_t*)_alloca(inputSize * sizeof(wchar_t));
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			wideInput = 0;
		}
		if (wideInput == 0)
			return 0;
		if (MultiByteToWideChar(page, MB_PRECOMPOSED, src, count, wideInput, inputSize) == 0)
			return 0;
		outputSize = LCMapStringW(locale, flags, wideInput, inputSize, 0, 0);
		if (outputSize == 0)
			return 0;
		if (flags & LCMAP_SORTKEY)
		{
			if (size != 0)
			{
				if (outputSize > size)
					return 0;
				if (LCMapStringW(locale, flags, wideInput, inputSize, (wchar_t*)dest, size) == 0)
					return 0;
			}
		}
		else
		{
			__try
			{
				result = (wchar_t*)_alloca(outputSize * sizeof(wchar_t));
			}
			__except (EXCEPTION_EXECUTE_HANDLER)
			{
				result = 0;
			}
			if (result == 0)
				return 0;
			if (LCMapStringW(locale, flags, wideInput, inputSize, result, outputSize) == 0)
				return 0;
			if (size == 0)
				outputSize = WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS,
					result, outputSize, 0, 0, 0, 0);
			else
				outputSize = WideCharToMultiByte(page, WC_COMPOSITECHECK | WC_SEPCHARS,
					result, outputSize, dest, size, 0, 0);
			if (outputSize == 0)
				return 0;
		}
		return outputSize;
	}
	return 0;
}

// HYPOTHESIS: the bound is the field width at 0x0073ebbb.
// FUNCTION: STARFLEETOP 0x0073eddf
unsigned int fn_0073eddf(const char* text, unsigned int limit)
{
	const char* p = text;
	unsigned int left = limit;
	while (left-- && *p)
		++p;
	if (!*p)
		return (unsigned int)(p - text);
	return limit;
}

#include <errno.h>

extern int g_0088ffc8;
double fn_0073f3c0(int kind, int operation, double first, double second, double value, unsigned int control);
unsigned int fn_0073f623(unsigned int control, unsigned int mask);

// HYPOTHESIS: domain error handling for the caller at 0x0073851e.
// FUNCTION: STARFLEETOP 0x0073ee0a
double fn_0073ee0a(int operation, double value, unsigned int control)
{
	if (!g_0088ffc8)
		return fn_0073f3c0(1, operation, value, 0.0, value, control);
	errno = EDOM;
	fn_0073f623(control, 0xffff);
	return value;
}

#include <fpieee.h>

int fn_0073f1a9(int flags, double* result, unsigned int control);
void fn_0073eef6(_FPIEEE_RECORD* record, unsigned int* control, int flags,
	int operation, double* operand, double* result);
int fn_0073f495(int flags);
double fn_0073f3c0(int kind, int operation, double first, double second,
	double result, unsigned int control);
void fn_0073f448(int kind);

// HYPOTHESIS: report one floating-point operand, leaving the second invalid.
// The handler can replace the result and the control word.
// FUNCTION: STARFLEETOP 0x0073ee5e
double fn_0073ee5e(int flags, int operation, double value, double result, unsigned int control)
{
	if (!fn_0073f1a9(flags, &result, control))
	{
		_FPIEEE_RECORD record;
		record.Operand2.OperandValid = 0;
		fn_0073eef6(&record, &control, flags, operation, &value, &result);
	}
	int type = fn_0073f495(flags);
	if (!g_0088ffc8 && type)
		return fn_0073f3c0(type, operation, value, 0.0, result, control);
	fn_0073f448(type);
	fn_0073f623(control, 0xffff);
	return result;
}

int fn_0073f606();
int fn_0073f614();

// HYPOTHESIS: 0x0073ee5e supplies an IEEE exception record. The handler
// can replace the floating-point result and change the caller's control word.
// FUNCTION: STARFLEETOP 0x0073eef6
void fn_0073eef6(_FPIEEE_RECORD* record, unsigned int* control, int flags,
	int operation, double* operand, double* result)
{
	*(unsigned int*)&record->Cause = 0;
	*(unsigned int*)&record->Enable = 0;
	*(unsigned int*)&record->Status = 0;
	unsigned char test = (unsigned char)flags;
	if (test & 16)
	{
		flags = EXCEPTION_FLT_INEXACT_RESULT;
		record->Cause.Inexact = 1;
	}
	if (test & 2)
	{
		flags = EXCEPTION_FLT_UNDERFLOW;
		record->Cause.Underflow = 1;
	}
	if (test & 1)
	{
		flags = EXCEPTION_FLT_OVERFLOW;
		record->Cause.Overflow = 1;
	}
	if (test & 4)
	{
		flags = EXCEPTION_FLT_DIVIDE_BY_ZERO;
		record->Cause.ZeroDivide = 1;
	}
	if (test & 8)
	{
		flags = EXCEPTION_FLT_INVALID_OPERATION;
		record->Cause.InvalidOperation = 1;
	}

	record->Enable.InvalidOperation = !(*control & 0x1);
	record->Enable.ZeroDivide = !(*control & 0x4);
	record->Enable.Overflow = !(*control & 0x8);
	record->Enable.Underflow = !(*control & 0x10);
	record->Enable.Inexact = !(*control & 0x20);
	int status = fn_0073f606();
	if (status & 0x1)
		record->Status.InvalidOperation = 1;
	if (status & 0x4)
		record->Status.ZeroDivide = 1;
	if (status & 0x8)
		record->Status.Overflow = 1;
	if (status & 0x10)
		record->Status.Underflow = 1;
	if (status & 0x20)
		record->Status.Inexact = 1;
	switch (*control & 0xc00)
	{
	case 0: record->RoundingMode = 0; break;
	case 0x800: record->RoundingMode = 2; break;
	case 0x400: record->RoundingMode = 1; break;
	case 0xc00: record->RoundingMode = 3; break;
	}
	switch (*control & 0x300)
	{
	case 0: record->Precision = 2; break;
	case 0x200: record->Precision = 1; break;
	case 0x300: record->Precision = 0; break;
	}
	record->Operation = operation;
	record->Operand1.OperandValid = 1;
	record->Operand1.Format = _FpFormatFp64;
	record->Operand1.Value.Fp64Value = *operand;
	record->Result.OperandValid = 1;
	record->Result.Format = _FpFormatFp64;
	record->Result.Value.Fp64Value = *result;
	fn_0073f614();
	RaiseException(flags, 0, 1, (const DWORD*)&record);

	if (record->Enable.InvalidOperation)
		*control &= ~0x1;
	if (record->Enable.ZeroDivide)
		*control &= ~0x4;
	if (record->Enable.Overflow)
		*control &= ~0x8;
	if (record->Enable.Underflow)
		*control &= ~0x10;
	if (record->Enable.Inexact)
		*control &= ~0x20;
	switch (record->RoundingMode)
	{
	case 0: *control &= ~0xc00; break;
	case 2: *control = (*control & ~0xc00) | 0x800; break;
	case 1: *control = (*control & ~0xc00) | 0x400; break;
	case 3: *control |= 0xc00; break;
	}
	// The original uses the same 0xc00 mask again here.
	switch (record->Precision)
	{
	case 0: *control = (*control & ~0xc00) | 0x300; break;
	case 1: *control = (*control & ~0xc00) | 0x200; break;
	case 2: *control &= ~0xc00; break;
	}
	*result = record->Result.Value.Fp64Value;
}
