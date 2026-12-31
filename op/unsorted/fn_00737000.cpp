// Unit:      unsorted/fn_00737000.cpp
// Functions: 0x007371d0 to 0x00737356, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef( FILE* stream );
void fn_0073aa41( FILE* stream );
int fn_00736d20( FILE* stream );
void fn_0073c959( FILE* stream );
int fn_0073ca17( int handle );
extern "C" int __cdecl _fclose_lk( FILE* stream );

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares two blocks of memory, byte by byte.
// In: a and b, the blocks, and count, the number of bytes, on the stack (the normal C
//   convention).
// Out: eax is 0 if they are the same, -1 if a comes first, 1 if b does. The bytes count as
//   numbers from 0 to 255.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memcmp from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memcmp: the code of memcmp.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007371d0
int __cdecl memcmp(const void* a, const void* b, size_t count)
{
	__asm
	{
		// eax = count. Nothing to compare: the result is 0.
		mov eax, dword ptr [esp + 0xc]
		test eax, eax
		je finish
		mov edx, dword ptr [esp + 4]
		push esi
		push edi
		// esi = a, edi = b. Are both addresses divisible by 4?
		mov esi, edx
		mov edi, dword ptr [esp + 0x10]
		or edx, edi
		and edx, 3
		je words
		// No: byte by byte, one first if count is odd, then in pairs.
		test eax, 1
		je pairs
		mov cl, byte ptr [esi]
		cmp cl, byte ptr [edi]
		jne setSign
		inc esi
		inc edi
		dec eax
		je same
	pairs:
		mov cl, byte ptr [esi]
		mov dl, byte ptr [edi]
		_emit 0x38		// cmp cl, dl
		_emit 0xd1
		jne setSign
		mov cl, byte ptr [esi + 1]
		mov dl, byte ptr [edi + 1]
		_emit 0x38		// cmp cl, dl
		_emit 0xd1
		jne setSign
		add edi, 2
		add esi, 2
		sub eax, 2
		jne pairs
	same:
		pop edi
		pop esi
	finish:
		ret
	words:
		// Yes: whole words of 4 bytes.
		mov ecx, eax
		and eax, 3
		shr ecx, 2
		je tail
		repe cmpsd
		je tail
		// Two words differ: find the first byte that does, the lowest one first.
		mov ecx, dword ptr [esi - 4]
		mov edx, dword ptr [edi - 4]
		_emit 0x38		// cmp cl, dl
		_emit 0xd1
		jne different
		_emit 0x38		// cmp ch, dh
		_emit 0xf5
		jne different
		shr ecx, 0x10
		shr edx, 0x10
		_emit 0x38		// cmp cl, dl
		_emit 0xd1
		jne different
		_emit 0x38		// cmp ch, dh
		_emit 0xf5
	different:
		// Different. The carry flag says whether the byte of a was lower; turn it into -1 or
		// 1.
		mov eax, 0
	setSign:
		sbb eax, eax
		pop edi
		sbb eax, -1
		pop esi
		ret
	tail:
		// The 0 to 3 bytes left, read as one word.
		test eax, eax
		je same
		mov edx, dword ptr [esi]
		mov ecx, dword ptr [edi]
		_emit 0x38		// cmp dl, cl
		_emit 0xca
		jne different
		dec eax
		je tailSame
		_emit 0x38		// cmp dh, ch
		_emit 0xee
		jne different
		dec eax
		je tailSame
		and ecx, 0xff0000
		and edx, 0xff0000
		cmp edx, ecx
		jne different
		dec eax
	tailSame:
		pop edi
		pop esi
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Finds the first byte with a given value in a block of memory.
// In: block; value, whose lowest byte is used; count, the number of bytes to look at: on the
//   stack (the normal C convention).
// Out: eax is the address of the byte, or 0 if there is none.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memchr from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memchr: the code of memchr.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00737280
void* __cdecl memchr(const void* block, int value, size_t count)
{
	__asm
	{
		// eax = count, edx = block, bl = value.
		mov eax, dword ptr [esp + 0xc]
		push ebx
		test eax, eax
		je none
		mov edx, dword ptr [esp + 8]
		xor ebx, ebx
		mov bl, byte ptr [esp + 0xc]
		// One byte at a time until the address is divisible by 4.
		test edx, 3
		je aligned
	lead:
		mov cl, byte ptr [edx]
		inc edx
		xor cl, bl
		je single
		dec eax
		je none
		test edx, 3
		jne lead
	aligned:
		// Repeat the byte in all four bytes of ebx.
		sub eax, 4
		jb tail
		push edi
		mov edi, ebx
		shl ebx, 8
		add ebx, edi
		mov edi, ebx
		shl ebx, 0x10
		add ebx, edi
		jmp four
	tailPop:
		pop edi
	tail:
		// The 0 to 3 bytes left.
		add eax, 4
		je none
	tailNext:
		mov cl, byte ptr [edx]
		inc edx
		xor cl, bl
		je single
		dec eax
		jne tailNext
	none:
		// Not found: eax is 0 here.
		pop ebx
		ret
	nextFour:
		sub eax, 4
		jb tailPop
	four:
		// Four bytes at once. Where one is the wanted byte, the exclusive or gives 0; the sum
		// with 0x7efefeff shows whether there may be a 0.
		mov ecx, dword ptr [edx]
		xor ecx, ebx
		mov edi, 0x7efefeff
		add edi, ecx
		xor ecx, 0xffffffff
		xor ecx, edi
		add edx, 4
		and ecx, 0x81010100
		je nextFour
		// Which byte? If none after all, go on.
		mov ecx, dword ptr [edx - 4]
		xor cl, bl
		je at0
		xor ch, bl
		je at1
		shr ecx, 0x10
		xor cl, bl
		je at2
		xor ch, bl
		je at3
		jmp nextFour
	at3:
		pop edi
	single:
		// edx is past the byte found.
		lea eax, [edx - 1]
		pop ebx
		ret
	at2:
		lea eax, [edx - 2]
		pop edi
		pop ebx
		ret
	at1:
		lea eax, [edx - 3]
		pop edi
		pop ebx
		ret
	at0:
		lea eax, [edx - 4]
		pop edi
		pop ebx
		ret
	}
}

// FUNCTION: STARFLEETOP 0x00737325
int __cdecl fclose( FILE* stream )
{
	int result = EOF;
	if ( stream->_flag & _IOSTRG )
		stream->_flag = 0;
	else
	{
		fn_0073a9ef( stream );
		result = _fclose_lk( stream );
		fn_0073aa41( stream );
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00737356
extern "C" int __cdecl _fclose_lk( FILE* stream )
{
	int result = EOF;
	if ( stream->_flag & ( _IOREAD | _IOWRT | _IORW ) )
	{
		result = fn_00736d20( stream );
		fn_0073c959( stream );
		if ( fn_0073ca17( stream->_file ) < 0 )
			result = EOF;
		else if ( stream->_tmpfname )
		{
			operator delete( stream->_tmpfname );
			stream->_tmpfname = 0;
		}
	}
	stream->_flag = 0;
	return result;
}
