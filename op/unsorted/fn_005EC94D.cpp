#include <string>
// FUNCTION: STARFLEETOP 0x005ec980
// FUNCTION: STARFLEETOP 0x005ec94d
std::string g_00c39388 = "MissionRelayNameC";

#include <string.h>

class fn_004d3ef7_object;
fn_004d3ef7_object* fn_004d3278( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6, long arg7 );

// HYPOTHESIS: an unnamed class that begins with a string; 0x005ec9b0 writes a name of at most
// 19 characters for its two arguments.
class fn_005eca87_class
{
public:
	fn_005eca87_class( int param_1, int param_2 );
	void fn_005ec9b0( int param_1, char *name, int param_2 );

	std::string field_0;
};

// FUNCTION: STARFLEETOP 0x005eca87
fn_005eca87_class::fn_005eca87_class( int param_1, int param_2 )
{
	char name[ 20 ];
	fn_005ec9b0( param_1, name, param_2 );
	if( name )
		fn_004d3278( (long) name, 0, 0, 0, 0, 800, 600 );
	field_0.assign( name );
}
