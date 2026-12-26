#ifndef fn_00576000_callbacks_h
#define fn_00576000_callbacks_h

// Callback receivers shared with tDataBaseHandler. Preserve the existing symbol bindings.
namespace nAsyncDatabaseProcedure { class tAddNews; }
namespace nAsyncDatabaseProcedure { class tGetNews; }
namespace nAsyncDatabaseProcedure { class tKillNews; }

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_00576027_owner
{
public:
	void fn_00576027(nAsyncDatabaseProcedure::tAddNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_0057606a_owner
{
public:
	void fn_0057606a(nAsyncDatabaseProcedure::tGetNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

// HYPOTHESIS: the owner holding the database at +0xd0 is unnamed
class fn_005760ad_owner
{
public:
	void fn_005760ad(nAsyncDatabaseProcedure::tKillNews** out);
	char m_pad[0xd0];
	void* m_d0;
};

#endif
