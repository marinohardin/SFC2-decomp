//	fn_006dbaf0_Value.h: the counted pointer whose copy constructor (0x006dbaf0) is called out of line.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dbaf0_Value_h
#define fn_006dbaf0_Value_h 1

namespace WONAPI { template< class T > class SmartPtr; }

// MATCH-ONLY: a specialization that only declares, so that the units that call it emit no copy.
class fn_006dbaf0_Value;
namespace WONAPI
{
template<> class SmartPtr< fn_006dbaf0_Value >
{
public:
	SmartPtr( const SmartPtr& other );

private:
	fn_006dbaf0_Value* m_value;
};
}

#endif
