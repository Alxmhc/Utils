#ifndef H_SHAKE
#define H_SHAKE

#include "keccak.h"

namespace hash
{
	template<uint_fast8_t HSZ>
	class Shake : public keccak_state<HSZ>
	{
	public:
		void Final(uint8_t* r, std::size_t sz)
		{
			this->Pad(0x1f);
			while (sz > this->block_size)
			{
				this->Fin(r, this->block_size);
				r += this->block_size;
				sz -= this->block_size;
			}
			if (sz != 0)
			{
				this->Fin(r, static_cast<uint_fast8_t>(sz));
			}
			this->Init();
		}
	};

	typedef Shake<16> Shake_128;
	typedef Shake<32> Shake_256;
}

#endif
