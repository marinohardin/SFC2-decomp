//	fn_004bcd69_class.h: the object 0x004bcd69 constructs; shared with unsorted/tDropListData.h.

#ifndef fn_004bcd69_class_h
#define fn_004bcd69_class_h 1

#include <vector>

class tString;

// HYPOTHESIS: layout inferred from the stores in 0x004bcd69 and the reads in 0x004c1e05. This is
// probably tListData itself (0x004bcb55 constructs tDropListData's value with it); the constructor
// is claimed under this name, so each word carries the names of both declarations.
class fn_004bcd69_class
{
public:
    fn_004bcd69_class();
    union { int field_00; int field_0; };	// tDropList::field_1a0
    union { int field_04; int field_4; };	// tDropList::field_1a4
    union { int field_08; int field_8; };	// tDropList::field_1a8
    union { int field_0c; int field_c; };	// tDropList::field_1ac
    std::vector< tString > *field_10;	// tDropList::field_1b0, the entries
};

#endif	// fn_004bcd69_class_h
