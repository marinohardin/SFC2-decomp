// Unit:      unsorted/fn_00401D61.cpp
// Functions: 0x00401d61 to 0x00401ff6, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFighterSpec.h"
#include "unsorted/fn_00402a26_Istream.h"
#include "unsorted/fn_004021cc_Object.h"
#include "unsorted/fn_004021d1_Holder.h"
#include "unsorted/fn_00402bb6_Istream.h"
#include "unsorted/fn_00402d31_Obj.h"
#include "unsorted/tFighterSpecMgr.h"
#include "unsorted/fn_00404230_open.h"
#include <sstream>

std::ostream& __cdecl fn_00404e8a(std::ostream& os, const std::string& str);
std::istream& __cdecl fn_00404f00(std::istream& _I, std::string& _X);

// The library's extractions as this tree names them: a string (0x00404f00), a long (0x00402a26).
#define READ_STRING(s, x) fn_00404f00((std::istream&)(s), x)
#define READ_LONG(s, x) ((fn_00402a26_Istream&)(s)).fn_00402a26(x)

// Reads the members from one line of text; false when +0x1c to +0x30 add up to zero.
// HYPOTHESIS: every instruction is the original's except that ebx and edi are swapped throughout:
// the original keeps the string destructor's address in ebx and the loop variables in edi.
// Tried, same score: a counter of its own for the second loop, the counter declared first, one more
// library header, the sum in the reverse order, locals for the two results in the second loop.
// Lower: a reference to m68[i] or a pointer to m68 in the second loop, a local for the sum, inline
// functions for the two extractions.
// FUNCTION: STARFLEETOP 0x00401d61
bool tFighterSpec::fn_00401d61(const std::string& text)
{
    bool ok = true;
    std::stringstream stream;
    fn_00404e8a(stream, text);
    std::string a[5];
    std::string b[5];
    long c[5];
    long d[5];
    std::string name;

    READ_LONG(READ_STRING(READ_STRING(stream, name), m08), m18);
    m04 = fn_00401bf1(name);
    int i;
    for (i = 0; i < 5; i++)
        READ_LONG(READ_STRING(READ_STRING(READ_LONG((std::istream&)stream, d[i]), b[i]), a[i]), c[i]);
    READ_STRING(READ_STRING(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(READ_LONG(
        READ_LONG(READ_LONG(READ_LONG((std::istream&)stream, m1c), m20), m24), m28), m2c), m30), m34), m38), m3c),
        m40), m48), m58);

    if (m1c + m20 + m24 + m28 + m2c + m30 == 0)
        ok = false;

    for (i = 0; i < 5; i++)
    {
        m68[i].m00 = d[i];
        m68[i].m0c = (char)c[i];
        m68[i].m08 = fn_00401c13(a[i]);
        m68[i].m04 = fn_00401c35(b[i]);
    }
    return ok;
}

// The default constructor closure of std::string: VC6 generates it, with no source line, and
// hands it to the vector constructor iterator for an array of strings.
// FUNCTION: STARFLEETOP 0x00401fe6 ??_F?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXXZ

extern char g_0083a3c0[];

// Reads the fighter table: two heading lines, then one record per line. False when the file
// does not open.
// FUNCTION: STARFLEETOP 0x00401ff6
bool tFighterSpecMgr::fn_00401ff6()
{
    char buffer[16000];

    ((fn_004021cc_Object*)this)->fn_004021cc();
    std::string line;
    std::ifstream file(g_0083a3c0, std::ios::in);
    if (!file.good())
        return false;

    ((fn_00402bb6_Istream&)file).fn_00402bb6(buffer, sizeof(buffer), '\n');
    ((fn_00402bb6_Istream&)file).fn_00402bb6(buffer, sizeof(buffer), '\n');
    while (!file.eof())
    {
        line = "";
        ((fn_00402bb6_Istream&)file).fn_00402bb6(buffer, sizeof(buffer), '\n');
        line = buffer;
        if (line[0] != 0)
        {
            tFighterSpec spec;
            fn_00402501(line);
            if (spec.fn_00401d61(line))
            {
                ((fn_004021d1_Holder*)this)->fn_004021d1((const fn_004021d1_Record*)&spec);
                ((fn_00402d31_Obj*)&m10)->fn_00402d31((int)&spec);
            }
        }
    }
    return true;
}
