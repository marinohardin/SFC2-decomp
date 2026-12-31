//	fn_005d9200_object.h: an object holding two balanced trees.
// Evidence:  calls (original names and files unknown)

#ifndef fn_005d9200_object_h
#define fn_005d9200_object_h 1

#include "unsorted/fn_005d913f_object.h"
#ifdef FN_005D9200_OBJECT_CONSTRUCTOR
#include "unsorted/fn_006dfe90_map.h"
#include "unsorted/fn_006e0150_tree.h"
#endif

// HYPOTHESIS: the object a tree node at 0x005d9200 points to: a counted pointer at +0x00,
// released by its inlined destructor.
class fn_005d9200_value
{
public:
    ~fn_005d9200_value();

    fn_0046de63_object *m00;
};

inline fn_005d9200_value::~fn_005d9200_value()
{
    if (m00)
        m00->FUN_0046de63();
}

// HYPOTHESIS: a 20-byte balanced tree (a head node at +0x04 whose left link is the first
// node, a second node at +0x08, its size at +0x10; each node holds its key at +0x0c and its
// value at +0x10). Its destructor (0x005d9281), its range erase (0x005d9329) and its
// iterator's increment (0x0052e144) are called out of line.
struct fn_005d9281_tree
{
    struct node
    {
        node *left;
        node *parent;
        node *right;
        long first;
        fn_005d9200_value *second;
        char color; // red 0, black 1
        char isnil;
    };
    class iterator
    {
    public:
        iterator(node *n) : m_node(n) {}
        node &operator*() const { return *m_node; }
        iterator &fn_0052e144();
        iterator &operator++() { return fn_0052e144(); }
        iterator operator++(int) { iterator tmp = *this; ++*this; return tmp; }
        bool operator!=(const iterator &other) const { return m_node != other.m_node; }
        node *m_node;
    };
    ~fn_005d9281_tree();
    iterator fn_005d9329(iterator first, iterator last);
    iterator fn_0060ac82(iterator where);
    void fn_005d9411(node *n);
    iterator begin() { return iterator(m_head->left); }
    iterator end() { return iterator(m_head); }
    char m_0x00[0x04];
    node *m_head;
    node *m_nil;
    char m_0x0c[0x04];
    long m_size;
};

// HYPOTHESIS: a member at +0x14, a second 20-byte balanced tree of the same shape whose
// destructor is 0x005d92b9 and whose range erase is 0x005d939d.
struct fn_005d92b9_object
{
    // HYPOTHESIS: its range erase steps with the same out-of-line increment (0x0052e144) as
    // fn_005d9281_tree, so the two trees share one node and iterator shape here.
    typedef fn_005d9281_tree::node node;
    typedef fn_005d9281_tree::iterator iterator;
    ~fn_005d92b9_object();
    iterator fn_005d939d(iterator first, iterator last);
    iterator fn_005d9441(iterator where);
    void fn_005d96ac(node *n);
    void fn_00556fd0(node *n);
    static node *fn_min(node *p);
    static node *fn_max(node *p);
    void fn_00558526(node *n);
    iterator begin() { return iterator(m_head->left); }
    iterator end() { return iterator(m_head); }
    char m_0x00[0x04];
    node *m_head;
    node *m_nil;
    char m_0x0c[0x04];
    long m_size;
};

// HYPOTHESIS: an object owning a tree of values at +0x00, deleting each value when destroyed.
class fn_005d9200_object
{
public:
    ~fn_005d9200_object();

#ifdef FN_005D9200_OBJECT_CONSTRUCTOR	// MATCH-ONLY: for 0x006de820, which expands the constructor
    fn_005d9200_object() : m00( std::less<unsigned long>(), true, std::allocator<unsigned long>() ), m28( true ) {}

    fn_006e0150_tree m00;	// the two trees below, by the classes their constructors are claimed on
    fn_006dfe90_map m14;
    bool m28;
#else
    fn_005d9281_tree m00;
    fn_005d92b9_object m14;
#endif
};

#endif
