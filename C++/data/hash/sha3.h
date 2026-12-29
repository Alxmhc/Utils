#ifndef H_SHA3
#define H_SHA3

#include "keccak.h"

namespace hash
{
	template<uint_fast8_t HSZ>
	class SHA3 : public keccak_state<HSZ>
	{
	public:
		static const uint_fast8_t hash_size = HSZ;

		void Final(uint8_t* r)
		{
			this->Pad(0x06);
			this->Fin(r, HSZ);
			this->Init();
		}
	};

	typedef SHA3<28> SHA3_224;
	typedef SHA3<32> SHA3_256;
	typedef SHA3<48> SHA3_384;
	typedef SHA3<64> SHA3_512;
}

#endif
