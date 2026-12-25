//	CSymbolEngine.h
//
//	The debug symbol engine of the exception handler.
//
#if !defined( CSymbolEngine_h )
#define CSymbolEngine_h


// The global's name and type are the SDK's (0x00c7fcf8).
// HYPOTHESIS: CSymbolEngine has a virtual destructor (its scalar deleting destructor is 0x00712350);
// the global's destructor calls it through the vtable.
class CSymbolEngine
{
public:
	virtual ~CSymbolEngine();
	void* scalar_deleting_destructor(unsigned char flags);

	// The process handle tCallStack::BuildCallStack (0x007120a0) also gives to SymInitialize.
	void*	field_4;
};

// BuildCallStack allocates 8 bytes.
typedef char CSymbolEngine_size_is_0x8[ sizeof( CSymbolEngine ) == 0x8 ? 1 : -1 ];

#endif
