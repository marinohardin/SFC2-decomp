// Unit:      unsorted/tQuickTipRectangle.cpp
// Functions: 0x004ca947 to 0x004ca9a9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVisObject.h"
#include "unsorted/tAsset.h"

// HYPOTHESIS: a tVisObject by the inlined base destructor at 0x004ca9a9. Only the destructor is
// declared; the class's members and other virtuals are not recovered.
class tQuickTipRectangle : public tVisObject
{
public:
    virtual ~tQuickTipRectangle();
    // 0x004ca947: slot 36, which takes the rectangle's size from its asset.
    virtual void vfunction37( tAsset *asset );
};

// FUNCTION: STARFLEETOP 0x004ca947
void tQuickTipRectangle::vfunction37( tAsset *asset )
{
    field_48 = asset->field_04;
    tGenericRectAsset *rect = dynamic_cast< tGenericRectAsset * >( asset );
    if ( rect )
        field_34.mSet( 0, 0, rect->field_5C, rect->field_5E );
}

// MATCH-ONLY: never called; the constructor this instantiates stores the vftable, so the unit
// emits the deleting destructor (0x004ca98d). The original's factory (0x004ca902) is elsewhere.
tVisObject *tQuickTipRectangle_emit()
{
	return new tQuickTipRectangle;
}

// The body is empty in the original: all 58 bytes are the inlined base destructor and its frame.
// FUNCTION: STARFLEETOP 0x004ca98d
// FUNCTION: STARFLEETOP 0x004ca9a9
tQuickTipRectangle::~tQuickTipRectangle()
{
}
