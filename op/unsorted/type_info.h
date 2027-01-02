#ifndef UNSORTED_TYPE_INFO_H
#define UNSORTED_TYPE_INFO_H

// The compiler's <typeinfo.h> declaration, repeated here so the manifest can see the class.
class type_info
{
public:
	virtual ~type_info();
	const char* name() const;
	int operator==( const type_info& rhs ) const;
private:
	void* _m_data;
	char _m_d_name[1];
};

#endif
