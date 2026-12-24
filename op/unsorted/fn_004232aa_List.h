//	fn_004232aa_List.h: the two-ended list of unsorted/fn_00423000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004232aa_List_h
#define fn_004232aa_List_h 1

// HYPOTHESIS: a two-ended list (head at +0, tail at +4, links at +0x38/+0x3c); moves a node to the tail.
struct fn_004232aa_List {
    int* fHead;
    int* fTail;
    void fn_00423405(int* node);
    void fn_004232aa(int* node);
    void fn_00423384();
    int* fn_00423402();
};

#endif	// fn_004232aa_List_h
