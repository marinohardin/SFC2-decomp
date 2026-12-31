// Unit:      Common/Debug/CallStack.cpp
// Functions: 0x007111f0 to 0x007120a0, 12 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: Read is the copy in unsorted/fn_00428313.cpp; the expanded one is below
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: defined below, on the expanded read
#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32u write
#define DATASTORE_BUFFER_FILE ".\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: StreamIn's inlined reads throw with the original's file and lines
#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
#define FN_0041A2F0_OSTREAM_INLINE_FLUSH	// MATCH-ONLY: the stack's inserter expands flush
#include "unsorted/fn_00402e5d_streambuf.h"	// MATCH-ONLY: the stream buffer's members are never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: put (0x0041a403) is called, never emitted here
#include "Common/Thread/Thread.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/CSymbolEngine.h"
#include <windows.h>
#include <imagehlp.h>
#include <algorithm>
#include <vector>

// MATCH-ONLY: tBuffer::Read under another name, where the original expands it (0x00711980); a call of Read
// itself would make this unit emit a second copy of 0x00428313.
class fn_00711980_buffer : public nDataStore::tBuffer
{
public:
	void	ReadExpanded( byte* data, int32 size, nDataStore::iPos getPos ) const
	{
		if( getPos + size > Size() )
		{
			throw except::tOutOfBounds( "tBuffer", 0, Size(), getPos + size, DATASTORE_BUFFER_FILE, 129 );
		}

		iBuffer::const_iterator start = fBuffer.begin() + getPos;
		iBuffer::const_iterator end = start + size;

		std::copy( start, end, data );
	}
};

inline nDataStore::tInput& nDataStore::tInput::operator>>( int32u& value )
{
	( (const fn_00711980_buffer*)fBuffer )->ReadExpanded( (byte*)&value, sizeof( value ), fGetPos );
	fGetPos += sizeof( value );

	return *this;
}

extern std::auto_ptr<CSymbolEngine> fSymbolEngine;

// The callback StackWalk asks for a module's base address.
DWORD __stdcall fn_00712370( HANDLE process, DWORD address );
// Describes a code address in the text.
DWORD ConvertAddress( DWORD address, char* text );

#include "unsorted/tCompactStackPred.h"
// The struct is in unsorted/tCompactStackPred.h.

// MATCH-ONLY: the library's string inserter (0x00404e8a) with sputc expanded, as in Common/Log/Log.cpp.
inline std::ostream& fn_emit_007111f0( std::ostream& stream, const std::string& text )
{
	for( size_t i = 0; i < text.size(); ++i )
	{
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), stream.rdbuf()->fn_sputc_unused( text[i] ) ) )
			break;
	}
	return stream;
}

// MATCH-ONLY: opens the protected fields to the inserter below; the SDK's header names no friend.
class fn_007111f0_stack : public tCallStack
{
public:
	using tCallStack::fCallStackSize;
	using tCallStack::fCallStack;
};

// FUNCTION: STARFLEETOP 0x007111f0
std::ostream& operator<<( std::ostream& stream, tCallStack& callStack )
{
	callStack.CompactStack();

	fn_007111f0_stack& stack = static_cast<fn_007111f0_stack&>( callStack );
	for( int32u i = 0; i < stack.fCallStackSize; i++ )
	{
		fn_emit_007111f0( stream, stack.fCallStack[i] ) << std::endl;
	}

	return stream;
}

// MATCH-ONLY: the library's string::find, as op/xstring has it, with the step to the next candidate
// written through a second count; find itself gives the count and the position each other's register.
inline std::string::size_type fn_emit_00711330( const std::string& line, const char* text,
	std::string::size_type start, std::string::size_type length )
{
	if( length == 0 && start <= line.size() )
		return start;
	std::string::size_type count;
	if( start < line.size() && length <= ( count = line.size() - start ) )
	{
		const char* found;
		const char* position;
		for( count -= length - 1, position = line.begin() + start;
			( found = std::char_traits<char>::find( position, count, *text ) ) != 0; )
		{
			if( std::char_traits<char>::compare( found, text, length ) == 0 )
				return found - line.begin();
			std::string::size_type remaining = count - ( found - position + 1 );
			position = found + 1;
			count = remaining;
		}
	}
	return std::string::npos;
}

// FUNCTION: STARFLEETOP 0x00711330
bool tCallStack::tCompactStackPred::operator()( const std::string& line )
{
	for( int32u i = 0; i < fSkipLinePhraseList.size(); i++ )
	{
		if( fn_emit_00711330( line, fSkipLinePhraseList[i].c_str(), 0, fSkipLinePhraseList[i].size() ) != std::string::npos )
			return true;
	}

	return false;
}

// FUNCTION: STARFLEETOP 0x00711450
tCallStack::tCallStack( bool recordCurStack )
	: fCallStackSize( 0 )
{
	if( recordCurStack )
		BuildCallStack();
}

// FUNCTION: STARFLEETOP 0x007114d0
// FUNCTION: STARFLEETOP 0x007114f0
tCallStack::~tCallStack()
{
}

// FUNCTION: STARFLEETOP 0x00711550
tCallStack& tCallStack::operator=( const tCallStack& copy )
{
	if( this != &copy )
	{
		ClearStackInfo();

		for( int32u i = 0; i < copy.fCallStackSize; i++ )
		{
			fCallStack[fCallStackSize] = copy.fCallStack[i];
			fCallStackSize++;
		}
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x00711700
void tCallStack::StreamOut( nDataStore::tOutput& output ) const
{
	output << fCallStackSize;

	for( int32u i = 0; i < fCallStackSize; i++ )
	{
		output << fCallStack[i];
	}
}

// FUNCTION: STARFLEETOP 0x00711980
void tCallStack::StreamIn( nDataStore::tInput& input )
{
	input >> fCallStackSize;

	for( int32u i = 0; i < fCallStackSize; i++ )
	{
		input >> fCallStack[i];
	}
}

// FUNCTION: STARFLEETOP 0x00711ba0
void tCallStack::AddCallstack( const tCallStack& other )
{
	if( other.fCallStackSize > 0 && fCallStackSize < kMaxStackTrace )
	{
		fCallStack[fCallStackSize] = "------ NEXT STACK ------";
		fCallStackSize++;

		for( int32u i = 0; i < other.fCallStackSize && fCallStackSize < kMaxStackTrace; i++ )
		{
			fCallStack[fCallStackSize] = other.fCallStack[i];
			fCallStackSize++;

			if( fCallStackSize >= kMaxStackTrace )
				CompactStack();
		}
	}
}

// FUNCTION: STARFLEETOP 0x00711df0
void tCallStack::ClearStackInfo()
{
	for( int32u i = 0; i < fCallStackSize; i++ )
	{
		fCallStack[i].erase();
	}

	fCallStackSize = 0;
}

// FUNCTION: STARFLEETOP 0x00711ef0
void tCallStack::CompactStack()
{
	std::string* newEnd = std::remove_if( fCallStack, fCallStack + fCallStackSize, tCompactStackPred() );
	// MATCH-ONLY: validate( newEnd - fCallStack >= 0 ), written out for the original's path and line
	if( !(newEnd - fCallStack >= 0) )
	{
		nException::tValidationFailed failed( "newEnd - fCallStack >= 0", "F:\\Projects\\Taldren\\Projects\\Common\\Debug\\CallStack.cpp", 169 );
		failed.ReportException();
	}

	int32u newSize = newEnd - fCallStack;
	for( int32u i = newSize; i < fCallStackSize; i++ )
	{
		fCallStack[i].erase();
	}

	fCallStackSize = newSize;
}

// FUNCTION: STARFLEETOP 0x007120a0
void tCallStack::BuildCallStack()
{
	HANDLE process = ::GetCurrentProcess();

	if( fSymbolEngine.get() == NULL )
	{
		fSymbolEngine = std::auto_ptr<CSymbolEngine>( new CSymbolEngine );
		::SymSetOptions( ::SymGetOptions() | SYMOPT_LOAD_LINES );
		fSymbolEngine.get()->field_4 = process;
		if( !::SymInitialize( process, NULL, FALSE ) )
		{
			delete fSymbolEngine.release();
		}
	}

	std::vector<DWORD> addresses;

	CONTEXT context;
	context.ContextFlags = CONTEXT_FULL;
	if( ::GetThreadContext( ::GetCurrentThread(), &context ) )
	{
		STACKFRAME frame;
		memset( &frame, 0, sizeof( frame ) );
		frame.AddrPC.Mode = AddrModeFlat;
		frame.AddrPC.Offset = context.Eip;
		frame.AddrStack.Offset = context.Esp;
		frame.AddrFrame.Offset = context.Ebp;
		frame.AddrStack.Mode = AddrModeFlat;
		frame.AddrFrame.Mode = AddrModeFlat;

		for( int32u i = 0; i < kMaxStackTrace; i++ )
		{
			if( !::StackWalk( IMAGE_FILE_MACHINE_I386, process, process, &frame, &context, NULL,
				::SymFunctionTableAccess, fn_00712370, NULL ) )
			{
				break;
			}

			if( frame.AddrPC.Offset != 0 )
				addresses.push_back( frame.AddrPC.Offset );
		}

		fCallStackSize = 0;
		for( std::vector<DWORD>::iterator it = addresses.begin(); it != addresses.end(); it++ )
		{
			char text[520];
			ConvertAddress( *it, text );
			if( fCallStackSize >= kMaxStackTrace )
				break;

			fCallStack[fCallStackSize] = text;
			fCallStackSize++;
		}
	}
}
