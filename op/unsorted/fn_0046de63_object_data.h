//	fn_0046de63_object_data.h: the counted byte block that 0x0046de63 releases.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0046de63_object_data_h
#define fn_0046de63_object_data_h 1

// HYPOTHESIS: 0x0046de63 is a non-virtual member called on a held pointer (a release
// or close); its class is not known yet.
class fn_0046de63_object
{
public:
    fn_0046de63_object(const char *data, unsigned long size, int param_3);
    void FUN_0046de63();

    long m00;
    long m04; // HYPOTHESIS: a reference count, raised with InterlockedIncrement on copy
    long m08;
    long m0c;
};

#endif
