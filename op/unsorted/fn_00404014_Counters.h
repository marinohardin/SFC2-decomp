//	fn_00404014_Counters.h: the class of 0x00404014, claimed in unsorted/fn_00404000.cpp.

#ifndef fn_00404014_Counters_h
#define fn_00404014_Counters_h 1

// HYPOTHESIS: a counter pair held through pointers at +0x1c and +0x2c; class and name unknown.
class fn_00404014_Counters
{
public:
    char pad_00[0x1c];
    int* m_pDown;
    char pad_20[0x0c];
    int* m_pUp;
    int fn_00404014();
};

#endif	// fn_00404014_Counters_h
