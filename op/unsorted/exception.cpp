// Unit:      unsorted/exception.cpp
// Functions: 0x007373a2 to 0x0073746c, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The C runtime's class, declared here so that the manifest tool finds it.
class exception
{
public:
	exception();
	virtual ~exception();
	virtual const char* what() const;

private:
	const char* _m_what;
	int _m_doFree;
};

// FUNCTION: STARFLEETOP 0x007373a2
exception::exception()
{
	_m_what = 0;
	_m_doFree = 0;
}

// FUNCTION: STARFLEETOP 0x0073746c
const char* exception::what() const
{
	return _m_what ? _m_what : "Unknown exception";
}
