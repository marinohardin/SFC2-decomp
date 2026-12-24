//	KeyName_00854220.h: an entry of the key name tables at 0x00854220 and 0x008543c0.
// Evidence:  the tables' readers (original name unknown)

#ifndef KeyName_00854220_h
#define KeyName_00854220_h 1

// HYPOTHESIS: a table of key names and their codes, ended by an empty name.
struct KeyName_00854220 {
    int code;
    char *name;
};

#endif	// KeyName_00854220_h
