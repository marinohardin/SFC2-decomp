// MATCH-ONLY: the original body is hand-written assembly, so it is inline assembly here. It
// compares two characters a turn and leaves 1 for equal strings.
// FUNCTION: STARFLEETOP 0x0062b350
extern "C" int CPU_CmpStrings(const char* string1, const char* string2)
{
    int result;

    __asm
    {
        mov edi, string1
        mov esi, string2
        mov ebx, 0
    compare:
        mov al, [esi]
        add edi, 2
        mov ah, [esi + 1]
        add esi, 2
        cmp al, [edi - 2]
        jne done
        cmp al, 0
        je equal
        cmp ah, [edi - 1]
        jne done
        cmp ah, 0
        jne compare
    equal:
        add ebx, 1
    done:
        mov result, ebx
    }

    return result;
}
