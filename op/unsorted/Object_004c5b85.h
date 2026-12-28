//	Object_004c5b85.h: the three-list object the functions of fn_004C5B85.cpp work on.
// Evidence:  calls (original name and file unknown)

#ifndef Object_004c5b85_h
#define Object_004c5b85_h 1

// HYPOTHESIS: The executable accesses three linked lists of 24-byte records.
struct Record_004c5b85 {
    Record_004c5b85 *next;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    Record_004c5b85(int a, int b, int c, int d, int e)
    { field_04 = a; field_10 = b; field_0c = c; field_08 = d; field_14 = e; }
    bool fn_004c5df6(int);
    bool fn_004c5e52(int *);
};
class Object_004c5b85 {
public:
    Record_004c5b85 *field_00;
    Record_004c5b85 *field_04;
    Record_004c5b85 *field_08;
    bool field_0c;
    // MATCH-ONLY: 0x004c5b85 is this class's constructor; it is claimed as a member function, so
    // the new in 0x004b3055 reaches it through this inline one, which hands its result back.
    Object_004c5b85(Object_004c5b85 *&result) { result = fn_004c5b85(); }
    Object_004c5b85 *fn_004c5b85();

    void fn_004c5bdd();
    bool fn_004c5be8(int, int, int, int, int);
    bool fn_004c5c33(int, int, int, int, int);
    void fn_004c5ca1(int);
    void fn_004c5cdf(int, int, int);
    void fn_004c5d08(int, int);
    int fn_004c5d2e(int, int);
    Record_004c5b85 *fn_004c5d5f(int, int);
    Record_004c5b85 *fn_004c5d80(int, int, int);
    void fn_004c5dbf(Record_004c5b85 *);
    bool fn_004c5ebf(int, int, int, int, int);
};

#endif	// Object_004c5b85_h
