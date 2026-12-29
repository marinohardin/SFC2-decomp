// Unit:      unsorted/tShipFlightPath_00528698.cpp
// Functions: 0x00528698 to 0x00528698, 1 in op/UNITS.tsv

#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tShipFlightPath.h"
#include "unsorted/fn_00527958_Holder.h"

// FUNCTION: STARFLEETOP 0x00528698
void tShipFlightPath::fn_00528698(class tView3D* view)
{
    if (view->mBeginPrimitive((ePrimitiveType)1)) {
        for (unsigned char i = 0; i < field_34; i++) {
            tPoint3 start = *(tPoint3*)&field_38[i];
            tPoint3 end = start + *(tPoint3*)((fn_00527958_Holder*)&field_38[i])->fn_00527965()
                * (field_38[i].field_14 * field_38[i].field_10);
            view->mVtxCoord(start);
            view->mVtxCoord(end);
        }
        view->mEndPrimitive();
    }
    if (view->mBeginPrimitive((ePrimitiveType)4)) {
        for (unsigned char i = 0; i < field_34; i++) {
            tPoint3 point = *(tPoint3*)&field_38[i];
            short heading = field_38[i].field_c;
            tPoint3 corner;
            corner.z = point.z;
            short angle = (heading + 0xf1c) & kAngleMask;
            corner.x = Cosine(angle) * 10.0f + point.x;
            corner.y = Sine(angle) * 10.0f + point.y;
            view->mVtxCoord(corner);
            view->mVtxCoord(point);
            angle = (heading - 0xf1c) & kAngleMask;
            corner.z = point.z;
            corner.x = Cosine(angle) * 10.0f + point.x;
            corner.y = Sine(angle) * 10.0f + point.y;
            view->mVtxCoord(corner);
        }
        view->mEndPrimitive();
    }
}
