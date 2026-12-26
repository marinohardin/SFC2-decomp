//	fn_005d97a8_object.h: the container whose destructor is 0x005d97a8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d97a8_object_h
#define fn_005d97a8_object_h 1

#include <memory>

class fn_005d97a8_object
{
public:
    // MATCH-ONLY: the library container's default constructor, inline.
    explicit fn_005d97a8_object( const std::allocator<int>& al = std::allocator<int>() )
        : m_00( al ), m_items( 0 ), m_count( 0 ), m_0c( 0 ), m_size( 0 ) {}
    ~fn_005d97a8_object();
    void fn_005f7aeb();
    void fn_005d97c1();
private:
    std::allocator<int> m_00;
    void **m_items;
    unsigned int m_count;
    unsigned int m_0c;
    unsigned int m_size;
};

#endif	// fn_005d97a8_object_h
