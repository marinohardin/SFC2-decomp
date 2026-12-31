// Unit:      unsorted/fn_007368B5.cpp
// Functions: 0x007368b5 to 0x00736fd6, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream);

// FUNCTION: STARFLEETOP 0x007368e5
extern "C" size_t __cdecl fwrite(const void* buffer, size_t size, size_t count, FILE* stream)
{
	fn_0073a9ef(stream);
	size_t written = fn_00736914(buffer, size, count, stream);
	fn_0073aa41(stream);
	return written;
}

#include <string.h>

int fn_00736d20(FILE* stream);
int fn_0073c2f9(int fd, const void* buf, unsigned int count);
int fn_0073c1e1(int ch, FILE* stream);

// HYPOTHESIS: the unlocked writer called by fwrite. It reports whole
// items even after a direct write transfers only part of the block.
// FUNCTION: STARFLEETOP 0x00736914
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream)
{
	size_t total = size * count;
	const char* src = (const char*)buffer;
	size_t remaining = total;
	if (!remaining)
		return 0;
	size_t block = (stream->_flag & 0x10c) ? stream->_bufsiz : 4096;
	while (remaining)
	{
		if ((stream->_flag & 0x108) && stream->_cnt)
		{
			size_t n = remaining < (size_t)stream->_cnt ? remaining : stream->_cnt;
			memcpy(stream->_ptr, src, n);
			stream->_cnt -= n;
			stream->_ptr += n;
			remaining -= n;
			src += n;
		}
		else if (remaining >= block)
		{
			if ((stream->_flag & 0x108) && fn_00736d20(stream))
				return (total - remaining) / size;
			size_t n = block ? remaining - remaining % block : remaining;
			int written = fn_0073c2f9(stream->_file, src, n);
			if (written != -1)
			{
				src += written;
				remaining -= written;
				if ((size_t)written >= n)
					continue;
			}
			stream->_flag |= 0x20;
			return (total - remaining) / size;
		}
		else
		{
			if (fn_0073c1e1(*src, stream) == EOF)
				return (total - remaining) / size;
			++src;
			--remaining;
			block = stream->_bufsiz;
			if ((int)block <= 0)
				block = 1;
		}
	}
	return count;
}

// 0x0040350a uses the low byte on success and tests against EOF.
// FUNCTION: STARFLEETOP 0x00736a1e
int fn_00736a1e(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)(*stream->_ptr++ = (char)ch)
		: fn_0073c1e1(ch, stream);
	fn_0073aa41(stream);
	return result;
}

int fn_00736a82(int ch, FILE* stream);

// FUNCTION: STARFLEETOP 0x00736a59
int fn_00736a59(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = fn_00736a82(ch, stream);
	fn_0073aa41(stream);
	return result;
}

void fn_0073c4e9(FILE* stream);

// HYPOTHESIS: unlocked byte pushback for 0x00736a59. A string stream can
// only back up over the same byte, since its input may be read-only.
// FUNCTION: STARFLEETOP 0x00736a82
int fn_00736a82(int ch, FILE* stream)
{
	if (ch == EOF || !(stream->_flag & 1) && (!(stream->_flag & 0x80) || stream->_flag & 2))
		return EOF;
	if (!stream->_base)
		fn_0073c4e9(stream);
	if (stream->_ptr == stream->_base)
	{
		if (stream->_cnt)
			return EOF;
		++stream->_ptr;
	}
	if (stream->_flag & 0x40)
	{
		if (*--stream->_ptr != (char)ch)
		{
			++stream->_ptr;
			return EOF;
		}
	}
	else
		*--stream->_ptr = (char)ch;
	++stream->_cnt;
	stream->_flag &= ~0x10;
	stream->_flag |= 1;
	return ch & 0xff;
}

int fn_0073c52d(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736af0
extern "C" int __cdecl fgetc(FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)*stream->_ptr++
		: fn_0073c52d(stream);
	fn_0073aa41(stream);
	return result;
}

__int64 fn_0073c609(FILE* stream);

// HYPOTHESIS: a 64-bit file position, with all bits set on failure.
// FUNCTION: STARFLEETOP 0x00736b21
int fn_00736b21(FILE* stream, fpos_t* position)
{
	*position = fn_0073c609(stream);
	return *position == -1 ? -1 : 0;
}

int fn_00736b6f(FILE* stream, long offset, int origin);

// FUNCTION: STARFLEETOP 0x00736b43
extern "C" int __cdecl fseek(FILE* stream, long offset, int origin)
{
	fn_0073a9ef(stream);
	int result = fn_00736b6f(stream, offset, origin);
	fn_0073aa41(stream);
	return result;
}

#include <errno.h>

long fn_00739bad(FILE* stream);
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: the unlocked fseek path resolves relative seeks before flushing.
// FUNCTION: STARFLEETOP 0x00736b6f
int fn_00736b6f(FILE* stream, long offset, int origin)
{
	if (!(stream->_flag & 0x83) || (origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END))
	{
		errno = EINVAL;
		return -1;
	}
	stream->_flag &= ~0x10;
	if (origin == SEEK_CUR)
	{
		offset += fn_00739bad(stream);
		origin = SEEK_SET;
	}
	fn_00736d20(stream);
	if (stream->_flag & 0x80)
		stream->_flag &= ~3;
	else if ((stream->_flag & 1) && (stream->_flag & 8) && !(stream->_flag & 0x400))
		stream->_bufsiz = 512;
	return fn_0073c7c1(stream->_file, offset, origin) == -1 ? -1 : 0;
}

// HYPOTHESIS: the two words read through the second argument hold a file position.
int fn_0073c899(FILE* stream, __int64 offset, int origin);

// FUNCTION: STARFLEETOP 0x00736bfc
int fn_00736bfc(FILE* stream, const fpos_t* position)
{
	return fn_0073c899(stream, *position, SEEK_SET);
}

#include <stdlib.h>

void fn_0073c959(FILE* stream);
extern int g_00c7fee0;

// HYPOTHESIS: 0x0074e321 passes the buffer and mode to setvbuf.
// An unbuffered stream uses the two-byte buffer inside the FILE.
// FUNCTION: STARFLEETOP 0x00736c14
int fn_00736c14(FILE* stream, char* buffer, int mode, unsigned int size)
{
	int result = 0;
	if (mode != _IONBF && (size < 2 || size > 0x7fffffff || (mode != _IOFBF && mode != _IOLBF)))
		return -1;
	size &= ~1;
	fn_0073a9ef(stream);
	fn_00736d20(stream);
	fn_0073c959(stream);
	stream->_flag &= ~0x3d0c;
	if (mode & _IONBF)
	{
		stream->_flag |= _IONBF;
		buffer = (char*)&stream->_charbuf;
		size = 2;
	}
	else if (!buffer)
	{
		buffer = (char*)malloc(size);
		if (!buffer)
		{
			++g_00c7fee0;
			result = -1;
		}
		else
			stream->_flag |= 0x408;
	}
	else
		stream->_flag |= 0x500;
	if (!result)
	{
		stream->_cnt = 0;
		stream->_bufsiz = size;
		stream->_ptr = stream->_base = buffer;
	}
	fn_0073aa41(stream);
	return result;
}

int fn_00736d85(int mode);
int fn_00736cf2(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736cc3
extern "C" int __cdecl fflush(FILE* stream)
{
	if (!stream)
		return fn_00736d85(0);
	fn_0073a9ef(stream);
	int result = fn_00736cf2(stream);
	fn_0073aa41(stream);
	return result;
}

int fn_0073c984(int fd);

// HYPOTHESIS: the extra flush at 0x4000 commits the stream's descriptor.
// FUNCTION: STARFLEETOP 0x00736cf2
int fn_00736cf2(FILE* stream)
{
	if (fn_00736d20(stream))
		return EOF;
	if (stream->_flag & 0x4000)
		return fn_0073c984(stream->_file) ? EOF : 0;
	return 0;
}

// HYPOTHESIS: flush a buffered writer and reset the buffer even on a short write.
// FUNCTION: STARFLEETOP 0x00736d20
int fn_00736d20(FILE* stream)
{
	int result = 0;
	if ((stream->_flag & 3) == 2 && (stream->_flag & 0x108))
	{
		int length = stream->_ptr - stream->_base;
		if (length > 0)
		{
			if (fn_0073c2f9(stream->_file, stream->_base, length) == length)
			{
				if (stream->_flag & 0x80)
					stream->_flag &= ~2;
			}
			else
			{
				stream->_flag |= 0x20;
				result = EOF;
			}
		}
	}
	stream->_ptr = stream->_base;
	stream->_cnt = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x00736d7c
int fn_00736d7c()
{
	return fn_00736d85(1);
}

extern FILE** g_00c81d60;
extern int g_00c82d80;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0073aa1e(int index, FILE* stream);
void fn_0073aa70(int index, FILE* stream);

// HYPOTHESIS: 0x00736cc3 passes zero for fflush(NULL). 0x00736d7c
// requests a count instead. Recheck the stream after locking it.
// FUNCTION: STARFLEETOP 0x00736d85
int fn_00736d85(int all)
{
	int count = 0;
	int error = 0;
	fn_0073b130(2);
	for (int i = 0; i < g_00c82d80; ++i)
	{
		if (!g_00c81d60[i] || !(g_00c81d60[i]->_flag & 0x83))
			continue;
		fn_0073aa1e(i, g_00c81d60[i]);
		if (g_00c81d60[i]->_flag & 0x83)
		{
			if (all == 1)
			{
				if (fn_00736cf2(g_00c81d60[i]) != EOF)
					++count;
			}
			else if (!all && (g_00c81d60[i]->_flag & 2) && fn_00736cf2(g_00c81d60[i]) == EOF)
				error = EOF;
		}
		fn_0073aa70(i, g_00c81d60[i]);
	}
	fn_0073b191(2);
	return all == 1 ? count : error;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Fills a block of memory with one byte value.
// In: to, the block; value, whose lowest byte is used; count, the number of bytes: on the
//   stack (the normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memset from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memset: the code of memset.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736e30
void* __cdecl memset(void* to, int value, size_t count)
{
	__asm
	{
		// edx = count, ecx = to.
		mov edx, dword ptr [esp + 0xc]
		mov ecx, dword ptr [esp + 4]
		test edx, edx
		je nothing
		// al = value. Fewer than 4 bytes: one at a time.
		xor eax, eax
		mov al, byte ptr [esp + 8]
		push edi
		mov edi, ecx
		cmp edx, 4
		jb last
		// The bytes up to the next address divisible by 4.
		neg ecx
		and ecx, 3
		je words
		sub edx, ecx
	single:
		mov byte ptr [edi], al
		inc edi
		dec ecx
		jne single
	words:
		// Repeat the byte in all four bytes of eax, and store whole words.
		mov ecx, eax
		shl eax, 8
		add eax, ecx
		mov ecx, eax
		shl eax, 0x10
		add eax, ecx
		mov ecx, edx
		and edx, 3
		shr ecx, 2
		je last
		rep stosd
		test edx, edx
		je done
	last:
		// The 1 to 3 bytes left.
		mov byte ptr [edi], al
		inc edi
		dec edx
		jne last
	done:
		// Return to.
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	nothing:
		mov eax, dword ptr [esp + 4]
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies a block of bytes. The two blocks may overlap.
// In: to, where the copy goes; from, the bytes to copy; count, how many: on the stack (the
//   normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memmove from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memmove: the code of memmove.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x00736e90): the function list cuts this function in pieces
// (0x00736e90 to 0x00737195), so the harness cannot compare it whole. The bytes are the
// original's 821. The six tables hold the original's addresses as plain numbers, because this
// compiler's assembler cannot write the address of a label there: the code runs only where
// the original has it, so it must not be linked at another address.
extern "C" __declspec(naked)
void* __cdecl memmove(void* to, const void* from, size_t count)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		// esi = from, ecx = count, edi = to.
		mov esi, dword ptr [ebp + 0xc]
		mov ecx, dword ptr [ebp + 0x10]
		mov edi, dword ptr [ebp + 8]
		// If to lies inside the source, the bytes must be copied from the last to the first,
		// or the copy would overwrite what it has yet to read.
		mov eax, ecx
		mov edx, ecx
		add eax, esi
		cmp edi, esi
		jbe up
		cmp edi, eax
		jb down
	up:
		// Upwards. Is to divisible by 4? Then copy whole words of 4 bytes, and at the end the
		// 0 to 3 bytes left.
		test edi, 3
		jne upAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
	upAlign:
		// No: copy 1 to 3 bytes first. Fewer than 4 bytes in all go straight to the last step.
		mov eax, edi
		mov edx, 3
		sub ecx, 4
		jb upFew
		and eax, 3
		add ecx, eax
		jmp dword ptr [LeadUpVec - 4 + eax*4]
	upFew:
		jmp dword ptr [TrailUpVec + 16 + ecx*4]
		nop
	upWords:
		// Fewer than 8 words: into the row of single moves at UnwindUp7.
		jmp dword ptr [UnwindUpVec + ecx*4]
		nop
	LeadUpVec:
		// Where to go on, by the address of the target divided by 4: remainder 1, 2 or 3. A
		// table of addresses, not code.
		_emit 0x00		// 0x00736f00, LeadUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x2c		// 0x00736f2c, LeadUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x50		// 0x00736f50, LeadUp3
		_emit 0x6f
		_emit 0x73
		_emit 0x00
	LeadUp1:
		// Remainder 1: three bytes to the next word.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		add esi, 3
		add edi, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadUp2:
		// Remainder 2: two bytes.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		add esi, 2
		add edi, 2
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		nop
	LeadUp3:
		// Remainder 3: one byte.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		inc esi
		shr ecx, 2
		inc edi
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindUpVec:
		// By the number of words left, 0 to 7. A table of addresses, not code.
		_emit 0xcf		// 0x00736fcf, UnwindUp0
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xbc		// 0x00736fbc, UnwindUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xb4		// 0x00736fb4, UnwindUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xac		// 0x00736fac, UnwindUp3
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xa4		// 0x00736fa4, UnwindUp4
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x9c		// 0x00736f9c, UnwindUp5
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x94		// 0x00736f94, UnwindUp6
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x8c		// 0x00736f8c, UnwindUp7
		_emit 0x6f
		_emit 0x73
		_emit 0x00
	UnwindUp7:
		// One move for each word left, the highest first.
		mov eax, dword ptr [esi + ecx*4 - 0x1c]
		mov dword ptr [edi + ecx*4 - 0x1c], eax
	UnwindUp6:
		mov eax, dword ptr [esi + ecx*4 - 0x18]
		mov dword ptr [edi + ecx*4 - 0x18], eax
	UnwindUp5:
		mov eax, dword ptr [esi + ecx*4 - 0x14]
		mov dword ptr [edi + ecx*4 - 0x14], eax
	UnwindUp4:
		mov eax, dword ptr [esi + ecx*4 - 0x10]
		mov dword ptr [edi + ecx*4 - 0x10], eax
	UnwindUp3:
		mov eax, dword ptr [esi + ecx*4 - 0xc]
		mov dword ptr [edi + ecx*4 - 0xc], eax
	UnwindUp2:
		mov eax, dword ptr [esi + ecx*4 - 8]
		mov dword ptr [edi + ecx*4 - 8], eax
	UnwindUp1:
		mov eax, dword ptr [esi + ecx*4 - 4]
		mov dword ptr [edi + ecx*4 - 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindUp0:
		// Now the bytes left.
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	TrailUpVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0xe8		// 0x00736fe8, TrailUp0
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xf0		// 0x00736ff0, TrailUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xfc		// 0x00736ffc, TrailUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x10		// 0x00737010, TrailUp3
		_emit 0x70
		_emit 0x73
		_emit 0x00
	TrailUp0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp1:
		// One byte left.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp2:
		// Two.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailUp3:
		// Three.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	down:
		// Downwards: the same from the end. The flag that makes string instructions run
		// downwards is set for the copy alone.
		lea esi, [ecx + esi - 4]
		lea edi, [ecx + edi - 4]
		test edi, 3
		jne downAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	downWords:
		// Fewer than 8 words.
		neg ecx
		jmp dword ptr [UnwindDownVec + 28 + ecx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	downAlign:
		// The end of the target is not divisible by 4.
		mov eax, edi
		mov edx, 3
		cmp ecx, 4
		jb downFew
		and eax, 3
		sub ecx, eax
		jmp dword ptr [LeadDownVec - 4 + eax*4]
	downFew:
		jmp dword ptr [TrailDownVec + ecx*4]
		nop
	LeadDownVec:
		// As LeadUpVec, for copying downwards. A table of addresses, not code.
		_emit 0x88		// 0x00737088, LeadDown1
		_emit 0x70
		_emit 0x73
		_emit 0x00
		_emit 0xa8		// 0x007370a8, LeadDown2
		_emit 0x70
		_emit 0x73
		_emit 0x00
		_emit 0xd0		// 0x007370d0, LeadDown3
		_emit 0x70
		_emit 0x73
		_emit 0x00
	LeadDown1:
		// Remainder 1: one byte.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		dec esi
		shr ecx, 2
		dec edi
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadDown2:
		// Remainder 2: two bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		sub esi, 2
		sub edi, 2
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		nop
	LeadDown3:
		// Remainder 3: three bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		sub esi, 3
		sub edi, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindDownVec:
		// By the number of words left, from 7 to 0. A table of addresses, not code.
		_emit 0x24		// 0x00737124, UnwindDown7
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x2c		// 0x0073712c, UnwindDown6
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x34		// 0x00737134, UnwindDown5
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x3c		// 0x0073713c, UnwindDown4
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x44		// 0x00737144, UnwindDown3
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x4c		// 0x0073714c, UnwindDown2
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x54		// 0x00737154, UnwindDown1
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x67		// 0x00737167, UnwindDown0
		_emit 0x71
		_emit 0x73
		_emit 0x00
	UnwindDown7:
		// One move for each word left, the lowest last.
		mov eax, dword ptr [esi + ecx*4 + 0x1c]
		mov dword ptr [edi + ecx*4 + 0x1c], eax
	UnwindDown6:
		mov eax, dword ptr [esi + ecx*4 + 0x18]
		mov dword ptr [edi + ecx*4 + 0x18], eax
	UnwindDown5:
		mov eax, dword ptr [esi + ecx*4 + 0x14]
		mov dword ptr [edi + ecx*4 + 0x14], eax
	UnwindDown4:
		mov eax, dword ptr [esi + ecx*4 + 0x10]
		mov dword ptr [edi + ecx*4 + 0x10], eax
	UnwindDown3:
		mov eax, dword ptr [esi + ecx*4 + 0xc]
		mov dword ptr [edi + ecx*4 + 0xc], eax
	UnwindDown2:
		mov eax, dword ptr [esi + ecx*4 + 8]
		mov dword ptr [edi + ecx*4 + 8], eax
	UnwindDown1:
		mov eax, dword ptr [esi + ecx*4 + 4]
		mov dword ptr [edi + ecx*4 + 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindDown0:
		jmp dword ptr [TrailDownVec + edx*4]
		mov edi, edi
	TrailDownVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0x80		// 0x00737180, TrailDown0
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x88		// 0x00737188, TrailDown1
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x98		// 0x00737198, TrailDown2
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0xac		// 0x007371ac, TrailDown3
		_emit 0x71
		_emit 0x73
		_emit 0x00
	TrailDown0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown1:
		// One byte left.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailDown2:
		// Two.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown3:
		// Three.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
	}
}
