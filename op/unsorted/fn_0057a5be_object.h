//	fn_0057a5be_object.h
//
//	The list 0x0057a5be clears; tMatchCharacter holds one at +0x228.
//
#if !defined( fn_0057a5be_object_h )
#define fn_0057a5be_object_h

struct fn_0057a5be_node {
    fn_0057a5be_node *next;
};

struct fn_0057a5be_alloc {
    int field_0;
};

class fn_0057a5be_object {
public:
    // HYPOTHESIS: 0x0057a5be is the list's destructor itself (0x0057c246 calls it for the member
    // at +0x228); it is claimed under a plain name, so the destructor forwards to it.
    ~fn_0057a5be_object() { fn_0057a5be(); }
    void fn_0057a5be();

    int field_0;
    fn_0057a5be_node *field_4;
    int field_8;
};

#endif
