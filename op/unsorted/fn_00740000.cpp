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
double fn_00740005( double value );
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

// The runtime library's own assembly: pieces of the x87 math routines.
extern unsigned char g_0088f510[];
extern unsigned char g_0088f51a[];
extern unsigned char g_0088f17a[];
void fn_0074068c();
void fn_0073e046();
void fn_0073e059();
void fn_0074017e();
void fn_007401c1();
int fn_00740227( double base, double exponent, double* result );

// MATCH-ONLY: the emitted bytes are a jne to 0x00740076; the code runs on into what follows 0x0074004e.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740020
void fn_00740020()
{
	__asm
	{
		mov byte ptr [ebp - 90h], 0feh
		or ch, ch
		_emit 75h
		_emit 4Bh
		fxch st(1)
		fyl2x
		jmp join
		mov byte ptr [ebp - 90h], 0feh
		xor ch, ch
		fldl2e
		fmulp st(1), st
	join:
		call fn_0074017e
		fld1
		faddp st(1), st
		test byte ptr [ebp - 9fh], 1
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740098
void fn_00740098()
{
	__asm
	{
		fstp st(0)
		fstp st(0)
		fld tbyte ptr [g_0088f510]
		mov byte ptr [ebp - 90h], 2
		ret
	}
}

// MATCH-ONLY: the emitted bytes are a jne to 0x00740093, inside the code before 0x00740098.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400aa
void fn_007400aa()
{
	__asm
	{
		fldln2
		fxch st(1)
		ftst
		wait
		fnstsw word ptr [ebp - 0a0h]
		wait
		test byte ptr [ebp - 9fh], 41h
		_emit 75h
		_emit 0D2h
		fyl2x
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400c4
void fn_007400c4()
{
	__asm
	{
		mov byte ptr [ebp - 90h], 2
		fstp st(0)
		fld tbyte ptr [g_0088f51a]
		ret
	}
}

// MATCH-ONLY: the emitted bytes are a jne to 0x0074012b, inside 0x00740129.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400d4
void fn_007400d4()
{
	__asm
	{
		or cl, cl
		_emit 75h
		_emit 53h
		ret
	}
}

// MATCH-ONLY: the emitted bytes are a short jump to 0x007400df, inside 0x007400dd.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400d9
void fn_007400d9()
{
	__asm
	{
		fldlg2
		_emit 0EBh
		_emit 02h
	}
}

// MATCH-ONLY: the emitted bytes are a jne to 0x00740093, inside the code before 0x00740098.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400dd
void fn_007400dd()
{
	__asm
	{
		fldln2
		fxch st(1)
		or cl, cl
		_emit 75h
		_emit 0AEh
		fyl2x
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007400ed
void fn_007400ed()
{
	__asm
	{
		call fn_007401c1
		fstp st(0)
		fstp st(0)
		or cl, cl
		jne infinite
		fldz
		cmp eax, 1
		jne done
		or ch, ch
		je done
		fchs
	done:
		ret
	infinite:
		mov byte ptr [ebp - 90h], 2
		fld tbyte ptr [g_0088f510]
		cmp eax, 1
		jne done
		or ch, ch
		je done
		fchs
		jmp done
	}
}

// MATCH-ONLY: the emitted bytes are a jump to 0x0073e048, inside 0x0073e046.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740129
void fn_00740129()
{
	__asm
	{
		fstp st(0)
		_emit 0E9h
		_emit 18h
		_emit 0DFh
		_emit 0FFh
		_emit 0FFh
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0074015f
void fn_0074015f()
{
	__asm
	{
		fstp st(0)
		fstp st(0)
		fld tbyte ptr [g_0088f510]
		mov byte ptr [ebp - 90h], 3
		ret
	}
}

// HYPOTHESIS: the function ends at 0x0074017e; the extent scored here runs on into the routine that starts there.
// MATCH-ONLY: the emitted bytes are a jne to 0x00740124, inside 0x007400ed.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740171
void fn_00740171()
{
	__asm
	{
		or cl, cl
		_emit 75h
		_emit 0AFh
		fstp st(0)
		fld tbyte ptr [g_0088f510]
		ret
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007401f5
void fn_007401f5()
{
	__asm
	{
		push esi
		sub esp, 74h
		mov esi, esp
		push esi
		sub esp, 8
		fstp qword ptr [esp]
		sub esp, 8
		fstp qword ptr [esp]
		wait
		fnsave [esi + 8]
		call fn_00740227
		add esp, 14h
		frstor [esi + 8]
		fld qword ptr [esi]
		add esp, 74h
		pop esi
		test eax, eax
		je done
		jmp fn_0073e059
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
		volatile double rounded = fn_00740005( value );
		if ( rounded == value )
		{
			value = value / g_0079e100;
			return fn_00740005( *(volatile double*)&value ) == value ? 2 : 1;
		}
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

// MATCH-ONLY: the emitted bytes are a short jump to 0x0074067b, inside 0x00740662.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740650
void fn_00740650()
{
	__asm
	{
		call fn_0074068c
		xchg ch, cl
		_emit 0EBh
		_emit 22h
	}
}

// MATCH-ONLY: the emitted bytes are a short jump to 0x0074067b, inside 0x00740662.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740659
void fn_00740659()
{
	__asm
	{
		call fn_0074068c
		fxch st(1)
		_emit 0EBh
		_emit 19h
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00740662
void fn_00740662()
{
	__asm
	{
		fabs
		fld1
		mov ch, cl
		xor cl, cl
		jmp join
		mov byte ptr [ebp - 90h], 0feh
		fabs
		fxch st(1)
		fabs
		fxch st(1)
	join:
		fpatan
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x0074068c
void fn_0074068c()
{
	__asm
	{
		fabs
		fld st(0)
		fld st(0)
		fld1
		fsubrp st(1), st
		fxch st(1)
		fld1
		faddp st(1), st
		fmulp st(1), st
		ftst
		wait
		fnstsw word ptr [ebp - 0a0h]
		wait
		test byte ptr [ebp - 9fh], 1
		jne invalid
		xor ch, ch
		fsqrt
		ret
	invalid:
		pop eax
		jmp fn_0073e046
	}
}

__declspec(naked)
// FUNCTION: STARFLEETOP 0x007406bc
void fn_007406bc()
{
	__asm
	{
		fstp st(0)
		fld tbyte ptr [g_0088f17a]
		ret
	}
}

// MATCH-ONLY: the emitted bytes are a jump to 0x0073e048, inside 0x0073e046.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007406db
void fn_007406db()
{
	__asm
	{
		fstp st(0)
		_emit 0E9h
		_emit 66h
		_emit 0D9h
		_emit 0FFh
		_emit 0FFh
	}
}

extern int g_00c7fea4;
extern double g_007bc040;
extern double g_007bc048;
extern double g_007bc050;
extern double g_007bc058;
extern double g_007bc060;
extern double g_007bc068;
void fn_00747512();

// Checks the result of a math routine in st0, reports an error through 0x00747512, then restores
// the control word saved in the caller's frame.
// MATCH-ONLY: the emitted bytes are "and ax, 20h" with an 8-bit constant; the inline assembler
// picks the form with a 16-bit one.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x007407ca
void fn_007407ca()
{
	__asm
	{
		cmp dword ptr [g_00c7fea4], 0
		jne restore
		fst qword ptr [ebp - 2d0h]
		mov al, byte ptr [ebp - 90h]
		or al, al
		je precision
		cmp al, 0ffh
		je range
		cmp al, 0feh
		je range
		or al, al
		je restore
		movsx eax, al
		mov dword ptr [ebp - 8eh], eax
		jmp failed
	precision:
		mov ax, word ptr [ebp - 0a4h]
		_emit 66h
		_emit 83h
		_emit 0E0h
		_emit 20h
		jne restore
		fstsw ax
		_emit 66h
		_emit 83h
		_emit 0E0h
		_emit 20h
		je restore
		mov dword ptr [ebp - 8eh], 8
		jmp failed
	restore:
		fldcw word ptr [ebp - 0a4h]
		wait
		ret
	range:
		mov ax, word ptr [ebp - 2cah]
		and ax, 7ff0h
		or ax, ax
		je tiny
		cmp ax, 7ff0h
		je large
		jmp precision
	tiny:
		mov dword ptr [ebp - 8eh], 4
		fld qword ptr [g_007bc058]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bc048]
		fstsw ax
		sahf
		jae failed
		fmul qword ptr [g_007bc068]
		jmp failed
	large:
		mov dword ptr [ebp - 8eh], 3
		fld qword ptr [g_007bc050]
		fxch st(1)
		fscale
		fstp st(1)
		fld st(0)
		fabs
		fcomp qword ptr [g_007bc040]
		fstsw ax
		sahf
		jbe failed
		fmul qword ptr [g_007bc060]
	failed:
		push esi
		push edi
		mov ebx, dword ptr [ebp - 94h]
		inc ebx
		mov dword ptr [ebp - 8ah], ebx
		test byte ptr [ebp - 2c8h], 1
		jne copied
		cld
		lea esi, [ebp + 8]
		lea edi, [ebp - 86h]
		movsd
		movsd
		cmp byte ptr [ebx + 0ch], 1
		je copied
		lea esi, [ebp + 10h]
		lea edi, [ebp - 7eh]
		movsd
		movsd
	copied:
		fstp qword ptr [ebp - 76h]
		lea eax, [ebp - 8eh]
		lea ebx, [ebp - 0a4h]
		push ebx
		push eax
		mov ebx, dword ptr [ebp - 94h]
		mov al, byte ptr [ebx + 0eh]
		movsx eax, al
		push eax
		call fn_00747512
		add esp, 0ch
		pop edi
		pop esi
		fld qword ptr [ebp - 76h]
		jmp restore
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
