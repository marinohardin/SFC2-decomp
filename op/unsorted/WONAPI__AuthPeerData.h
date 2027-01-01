//	WONAPI__AuthPeerData.h: what the lobby service knows of a peer: its certificates and keys.
// Evidence:  class (RTTI: WONAPI::AuthPeerData; original file unknown)

#ifndef WONAPI__AuthPeerData_h
#define WONAPI__AuthPeerData_h 1

// HYPOTHESIS: fn_006d7360_owner is this class. The names of the parameters and members, and what the
// pointers at +0x08 to +0x10 point at, go by how that class uses them. The value is the object of
// fn_006eed00_Object.h, whose copy 0x006ddee0 has too.
// MATCH-ONLY: two views of the members. unsorted/fn_006D6000.cpp sees the ones from which the
// compiler makes the destructor; unsorted/fn_006D7000.cpp has the constructor.
namespace WONAPI { class AuthPeerData : public WONAPI::RefCount
	{
	public:
#ifdef WONAPI_AUTH_CERTIFICATE_MEMBERS
		long field_4;	// HYPOTHESIS: the reference count
		fn_006d4b60_ref< fn_0046de63_Object > field_8;
		fn_006d4b60_ref< fn_0046de63_Object > field_c;
		fn_006d4b60_ref< fn_0046de63_Object > field_10;
		long field_14;
		fn_006d6a10_key field_18;
#else
		AuthPeerData( AuthCertificateBase* certificate, AuthPubKeyBlock* keys, const fn_006ddee0_Value& key, int margin, AuthCertificateBase* other );
		virtual ~AuthPeerData();	// 0x006d6fc0

	private:
		SmartPtr< AuthCertificateBase > field_08;
		SmartPtr< AuthCertificateBase > field_0c;
		SmartPtr< AuthPubKeyBlock > field_10;
		fn_006ddee0_Value field_18;
		int field_1c0;	// what fn_006d7360 adds to its margin
#endif
	};
}

#endif	// WONAPI__AuthPeerData_h
