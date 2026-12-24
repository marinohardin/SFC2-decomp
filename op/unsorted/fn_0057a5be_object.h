//	fn_0057a5be_object.h: the list whose destructor is 0x0057a5be.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0057a5be_object_h
#define fn_0057a5be_object_h 1

struct fn_0057a5be_node;

// HYPOTHESIS: a library list: member +4 is the sentinel node, +8 the count.
class fn_0057a5be_object {
public:
    void fn_0057a5be();
    // MATCH-ONLY: serves 0x005776a5, whose member destruction calls 0x0057a5be directly; the
    // function is claimed under its placeholder name, so the destructor forwards to it.
    ~fn_0057a5be_object() { fn_0057a5be(); }

    int field_0;
    fn_0057a5be_node *field_4;
    int field_8;
};

#endif // fn_0057a5be_object_h
