#ifndef fn_006eedf0_owner_h
#define fn_006eedf0_owner_h 1

class fn_006ef570_block;
namespace WONAPI { template< class T > class SmartPtr; }

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006eedf0_owner
{
public:
	char fn_006eedf0();
	// HYPOTHESIS: the plain form of a keyed block, as a counted pointer.
	WONAPI::SmartPtr< fn_006ef570_block > fn_006ef570( const void* data, unsigned long size );

	char	pad00[0x1a0];
	char	m_1a0;
};

#endif	// fn_006eedf0_owner_h
