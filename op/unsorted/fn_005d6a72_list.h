//	fn_005d6a72_list.h: the list 0x005d6a72 destroys.
// Evidence:  its destructor's callers (original class unknown)

#ifndef fn_005d6a72_list_h
#define fn_005d6a72_list_h 1

// HYPOTHESIS: the 0xc-byte list object whose destructor is 0x005d6a72 (original class unknown).
// The destructor erases the nodes from the head's first to the head (0x00450bff), frees the head
// at +4 and clears +4 and +8. tAIManager's constructor (0x005224fd) builds one at +0x16c0 (the
// one-byte member at +0, the head from 0x0052090a at +4, 0 at +8).
class fn_005d6a72_list {
public:
    ~fn_005d6a72_list();
    int m00;
    int m04;
    int m08;
};

typedef char fn_005d6a72_list_size_check[ sizeof( fn_005d6a72_list ) == 0xc ? 1 : -1 ];

#endif // fn_005d6a72_list_h
