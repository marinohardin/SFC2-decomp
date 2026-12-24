// Unit:      unsorted/nSwitch__tMessageCache.cpp
// Functions: 0x0072d7e0 to 0x0072d9b0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

namespace nSwitch
{

	// HYPOTHESIS: only the members the deleting destructor needs.
	class tMessageCache
	{
	public:
		virtual ~tMessageCache();
		tMessageCache* scalar_deleting_destructor( unsigned char flags );
	};

};

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x0072d7e0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tMessageCache* tMessageCache::scalar_deleting_destructor( unsigned char flags )
{
	this->tMessageCache::~tMessageCache();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
