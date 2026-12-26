//	unsorted/fn_005d3794_object.h
//
//	The owning pointer of the object fn_005d27f1 returns. Its functions are in
//	unsorted/fn_005D3000.cpp.

#if !defined( fn_005d3794_object_h )
#define fn_005d3794_object_h

class fn_005d28c1_object;

// HYPOTHESIS: an owning pointer behind a flag, as 0x005d978b's object.
class fn_005d3794_object
{
public:
	// HYPOTHESIS: the form of std::auto_ptr's constructor; fn_005d27f1 builds the temporary.
	explicit fn_005d3794_object( fn_005d28c1_object* value = 0 ) : m_flag( value != 0 ), m_value( value ) {}
	// MATCH-ONLY: throw(), as the original sets no unwind state for the temporary across this call.
	fn_005d3794_object& operator=( const fn_005d3794_object& other ) throw();
	~fn_005d3794_object();

	char m_flag;
	fn_005d28c1_object* m_value;
};

#endif
