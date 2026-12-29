// Unit:      unsorted/tMultiSelGroup_004BEE21.cpp
// Functions: 0x004bee21 to 0x004bef4d, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiSelGroup.h"
#include "unsorted/tMultiStateSel.h"
#include "unsorted/tSFCRadio.h"

// HYPOTHESIS: says whether the n-th child (from 1), a multiple state selector, is selected.
// FUNCTION: STARFLEETOP 0x004bee26
char tMultiSelGroup::fn_004bee26(int n)
{
    int i = 0;
    for (tObjBase *child = field_24; child; child = child->field_04) {
        if (++i == n) {
            tMultiStateSel *sel = dynamic_cast<tMultiStateSel *>(child);
            if (sel)
                return sel->field_17c;
        }
    }
    return 0;
}

// HYPOTHESIS: clears the n-th child (from 1).
// FUNCTION: STARFLEETOP 0x004bee67
void tMultiSelGroup::fn_004bee67(int n)
{
    int i = 0;
    for (tObjBase *child = field_24; child; child = child->field_04) {
        if (++i == n) {
            tMultiStateSel *sel = dynamic_cast<tMultiStateSel *>(child);
            if (sel)
                sel->fn_004c9848(false);
        }
    }
}

// HYPOTHESIS: selects the n-th child (from 1).
// FUNCTION: STARFLEETOP 0x004beea7
void tMultiSelGroup::fn_004beea7(int n)
{
    int i = 0;
    for (tObjBase *child = field_24; child; child = child->field_04) {
        if (++i == n) {
            tMultiStateSel *sel = dynamic_cast<tMultiStateSel *>(child);
            if (sel)
                sel->fn_004c9848(true);
        }
    }
}

// HYPOTHESIS: selects every multiple state selector among the children.
// FUNCTION: STARFLEETOP 0x004beee7
void tMultiSelGroup::fn_004beee7()
{
    for (tObjBase *child = field_24; child; child = child->field_04) {
        tMultiStateSel *sel = dynamic_cast<tMultiStateSel *>(child);
        if (sel)
            sel->fn_004c9848(true);
    }
}

// HYPOTHESIS: clears every multiple state selector among the children.
// FUNCTION: STARFLEETOP 0x004bef1a
void tMultiSelGroup::fn_004bef1a()
{
    for (tObjBase *child = field_24; child; child = child->field_04) {
        tMultiStateSel *sel = dynamic_cast<tMultiStateSel *>(child);
        if (sel)
            sel->fn_004c9848(false);
    }
}

// HYPOTHESIS: a factory for tSFCRadio; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004bef4d
tSFCRadio *fn_004bef4d()
{
	return new tSFCRadio;
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004bf51b ??_EtSFCRadio@@WNE@AEPAXI@Z
