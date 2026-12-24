// Unit:      unsorted/tNotifyWatchdog.cpp

// Name from the exe's RTTI. Only what the deleting destructor needs is declared.
class tNotifyWatchdog
{
public:
	virtual ~tNotifyWatchdog();
	tNotifyWatchdog* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x005ce5e6
tNotifyWatchdog* tNotifyWatchdog::scalar_deleting_destructor( unsigned char flags )
{
	this->tNotifyWatchdog::~tNotifyWatchdog();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
