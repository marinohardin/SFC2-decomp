//	fn_006172c0_owner.h: the class STARFLEETOP 0x006172c0 is claimed on.

#ifndef fn_006172c0_owner_h
#define fn_006172c0_owner_h

#include <map>
#include <vector>

class fn_00613f80_Target;
class fn_006141b0_class;

// HYPOTHESIS: the value kept in 0x00617080's container; its destructor is virtual, in slot 0.
class fn_00617080_Entry
{
public:
	virtual ~fn_00617080_Entry();
};

// HYPOTHESIS: the owner is not known; a member, as 0x00616fd0 is.
class fn_006172c0_owner
{
public:
	void fn_00617080( std::vector< fn_00617080_Entry* >* pEntries );
	void fn_00617140( std::vector< fn_00613f80_Target* >* pEntries );
	void fn_00617210( std::map< long, fn_006141b0_class* >* pEntries );
	void fn_006172c0( std::map< long, long >* pEntries );
};

#endif // fn_006172c0_owner_h
