//	fn_00510f11_record.h: the voice queue's 24-byte vector element.
// Evidence:  0x00510d8f, 0x00510f11 and 0x00511007 (original name and file unknown)

#ifndef fn_00510f11_record_h
#define fn_00510f11_record_h 1

// HYPOTHESIS: a 24-byte record (six dwords) kept in a vector at +0x10/+0x14 of the 0x00510f11 class.
struct fn_00510f11_record {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
    int m14;
};

#endif // fn_00510f11_record_h
