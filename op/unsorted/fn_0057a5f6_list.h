//	unsorted/fn_0057a5f6_list.h
//
//	The assignment of this list is in unsorted/fn_0057A000.cpp.

#if !defined( fn_0057a5f6_list_h )
#define fn_0057a5f6_list_h

// HYPOTHESIS: 0x0057a5f6 is a list's assignment operator in the standard library's shape
// (node: next, prev, value at +8); the element type, whose assignment is 0x005b63e9, is not
// identified yet.
class fn_0057a5f6_value {
public:
    fn_0057a5f6_value &operator=(const fn_0057a5f6_value &other);
};

struct fn_0057a5f6_node {
    fn_0057a5f6_node *next;
    fn_0057a5f6_node *prev;
    fn_0057a5f6_value value;
};

class fn_0057a5f6_iterator {
public:
    fn_0057a5f6_iterator(fn_0057a5f6_node *p) : ptr(p) {}
    fn_0057a5f6_value &operator*() const { return ptr->value; }
    fn_0057a5f6_iterator &operator++() { ptr = ptr->next; return *this; }
    fn_0057a5f6_iterator operator++(int) { fn_0057a5f6_iterator tmp = *this; ++*this; return tmp; }
    bool operator==(const fn_0057a5f6_iterator &other) const { return ptr == other.ptr; }
    bool operator!=(const fn_0057a5f6_iterator &other) const { return !(*this == other); }

    fn_0057a5f6_node *ptr;
};

class fn_0057a5f6_list {
public:
    fn_0057a5f6_list &operator=(const fn_0057a5f6_list &other);
    fn_0057a5f6_iterator begin() const { return fn_0057a5f6_iterator(field_4->next); }
    fn_0057a5f6_iterator end() const { return fn_0057a5f6_iterator(field_4); }
    fn_0057a5f6_iterator erase(fn_0057a5f6_iterator where);
    fn_0057a5f6_iterator insert(fn_0057a5f6_iterator where, const fn_0057a5f6_value &value);
    void insert(fn_0057a5f6_iterator where, fn_0057a5f6_iterator first, fn_0057a5f6_iterator last)
        { for (; first != last; ++first) insert(where, *first); }
    fn_0057a5f6_iterator erase(fn_0057a5f6_iterator first, fn_0057a5f6_iterator last)
        { while (first != last) erase(first++); return first; }

    int field_0;
    fn_0057a5f6_node *field_4;
    int field_8;
};

#endif
