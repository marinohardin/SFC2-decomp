//	fn_006e4ff0_text.h: shared by fn_006E4000.cpp and WONAPI__GetMOTDOp.h.

#ifndef fn_006e4ff0_text_h
#define fn_006e4ff0_text_h 1

#include <string>

// MATCH-ONLY: a temporary std::string whose destructor is expanded; with the library's own class this
// unit would emit a copy of the claimed one (0x005f762d). It is the library's _Tidy( true ) written out.
class fn_006e4ff0_text
{
public:
	~fn_006e4ff0_text()
	{
		if ( m_ptr == 0 )
			;
		else if ( refcnt( m_ptr ) == 0 || refcnt( m_ptr ) == std::string::_FROZEN )
			m_allocator.deallocate( m_ptr - 1, m_res + 2 );
		else
			--refcnt( m_ptr );
		m_ptr = 0, m_len = 0, m_res = 0;
	}
	const std::string& get() const { return *reinterpret_cast< const std::string* >( this ); }

private:
	static unsigned char& refcnt( const char* p ) { return ( (unsigned char*)p )[ -1 ]; }

	std::allocator< char > m_allocator;
	char* m_ptr;
	unsigned int m_len, m_res;
};

#endif	// fn_006e4ff0_text_h
