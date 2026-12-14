// Unit:      unsorted/tQuickTipRectangle.cpp
// Functions: 0x004ca947 to 0x004ca9a9, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVisObject.h"

// HYPOTHESIS: a tVisObject by the inlined base destructor at 0x004ca9a9. Only the destructor is
// declared; the class's members and other virtuals are not recovered.
class tQuickTipRectangle : public tVisObject
{
public:
    virtual ~tQuickTipRectangle();
};

// The deleting destructor at 0x004ca98d is left unclaimed: this definition alone does not emit it.
// The body is empty in the original: all 58 bytes are the inlined base destructor and its frame.
// FUNCTION: STARFLEETOP 0x004ca9a9
tQuickTipRectangle::~tQuickTipRectangle()
{
}
