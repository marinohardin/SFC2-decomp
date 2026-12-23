// HYPOTHESIS: the original body is hand-written assembly (a zero loaded with a move, the result
// kept in a stack slot, all of ebx, esi and edi saved); this is the same behaviour in C++.
// FUNCTION: STARFLEETOP 0x0062b350
extern "C" int CPU_CmpStrings(const char* string, const unsigned short* pairs)
{
    int result = 0;
    unsigned short pair;

    do
    {
        pair = *pairs;
        string += 2;
        pairs++;
        if ((char)pair != string[-2])
            return result;
        if ((char)pair == '\0')
            break;
        if ((char)(pair >> 8) != string[-1])
            return result;
    } while ((char)(pair >> 8) != '\0');

    result++;
    return result;
}
