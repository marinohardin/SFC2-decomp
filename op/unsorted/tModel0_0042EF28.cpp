// Unit:      unsorted/tModel0_0042EF28.cpp
// Functions: 0x0042ef28 to 0x0042ef28, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_spark_members	// for tPoint3::operator/=
#include "unsorted/tModel0.h"

#include <malloc.h>
#include <string.h>

// Builds field_2c: the end of each run of polygons with one corner field_02 value, and the middle
// of the vertices each run uses. The original indexes the polygon by the run's number, not by the
// loop's counter, so each pass of the polygon loop reads the same one; kept.
// HYPOTHESIS: every byte agrees; only the name of the callee at 0x007363f0 differs. _alloca calls
// it as __alloca_probe, the symbol table has the runtime's other name for the address, __chkstk.
// FUNCTION: STARFLEETOP 0x0042ef28
void tModel0::fn_0042ef28()
{
    field_2c.field_00 = true;
    field_2c.field_08 = 1;

    fn_0042eb52_Polygon** polygons = (fn_0042eb52_Polygon**)field_14;
    unsigned int id = polygons[0]->field_18->field_02;
    unsigned int i;
    for (i = 0; i < field_10; i++)
    {
        unsigned int next = polygons[i]->field_18->field_02;
        if (id != next)
        {
            field_2c.field_08++;
            id = next;
        }
    }

    field_2c.field_04 = new unsigned int[field_2c.field_08];
    if (!field_2c.field_04)
    {
        field_2c.field_08 = 0;
        return;
    }

    int run = 0;
    id = ((fn_0042eb52_Polygon**)field_14)[0]->field_18->field_02;
    for (i = 0; i < field_10; i++)
    {
        unsigned int next = ((fn_0042eb52_Polygon**)field_14)[i]->field_18->field_02;
        if (id != next)
        {
            id = next;
            field_2c.field_04[run++] = i;
        }
    }
    field_2c.field_04[run] = i;

    field_2c.field_0c = new tPoint3[field_2c.field_08];
    if (!field_2c.field_0c)
    {
        field_2c.field_08 = 0;
        if (field_2c.field_04)
        {
            delete field_2c.field_04;
            field_2c.field_04 = 0;
        }
        return;
    }

    unsigned int size = field_08 * sizeof(unsigned short);
    unsigned short* used = (unsigned short*)_alloca(size);
    int start = 0;
    for (int j = 0; j < (int)field_2c.field_08; j++)
    {
        tPoint3& center = field_2c.field_0c[j];
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        memset(used, 0, size);

        int count = 0;
        int end = field_2c.field_04[j];
        int polygonCount = end - start;
        fn_0042eb52_Polygon** first = (fn_0042eb52_Polygon**)field_14 + start;
        for (int k = 0; k < polygonCount; k++)
        {
            fn_0042eb52_Polygon* polygon = first[j];
            fn_0042ee2c_Object* corners = polygon->field_18;
            int cornerCount = polygon->field_00;
            for (int c = 0; c < cornerCount; c++)
            {
                unsigned int index = corners[c].field_00;
                if (!used[index])
                {
                    count++;
                    used[index] = 1;
                    center += field_0c[index];
                }
            }
        }
        if (count > 1)
            center /= (float)count;
        start = end;
    }
}
