#ifndef OP_UNSORTED_EXCEPTION_H
#define OP_UNSORTED_EXCEPTION_H

// The C runtime's class, declared here so that the manifest tool finds it.
class exception
{
public:
	exception();
	exception(const char* const& what);
	exception(const exception& that);
	virtual ~exception();
	virtual const char* what() const;

private:
	const char* _m_what;
	int _m_doFree;
};

#endif
