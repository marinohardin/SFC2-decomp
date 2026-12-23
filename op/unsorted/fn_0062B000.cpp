// HYPOTHESIS: the original body is hand-written assembly (a zero loaded with a move, the result
// kept in a stack slot, all of ebx, esi and edi saved); this is the same behaviour in C++.
// FUNCTION: STARFLEETOP 0x0062b350
extern "C" int CPU_CmpStrings(const char* string1, const char* string2)
{
    int result = 0;
    char first;
    char second;

    do
    {
        first = string2[0];
        string1 += 2;
        second = string2[1];
        string2 += 2;
        if (first != string1[-2])
            return result;
        if (first == '\0')
            break;
        if (second != string1[-1])
            return result;
    } while (second != '\0');

    result++;
    return result;
}
