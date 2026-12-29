#ifndef H_KECCAK
#define H_KECCAK

#include "../../math/base/math_.h"
#include "../../arr.h"
#include "../pack.h"

namespace hash
{
	template<uint_fast8_t HSZ>
	class keccak_state
	{
		uint64_t A[25];
		uint8_t offset;

		void write(uint8_t c)
		{
			const uint64_t t = c;
			A[offset >> 3] ^= t << ((offset % 8) * 8);
		}

		void Transform()
		{
			static const uint64_t RC[24] =
			{
				0x0000000000000001, 0x0000000000008082, 0x800000000000808a, 0x8000000080008000,
				0x000000000000808b, 0x0000000080000001, 0x8000000080008081, 0x8000000000008009,
				0x000000000000008a, 0x0000000000000088, 0x0000000080008009, 0x000000008000000a,
				0x000000008000808b, 0x800000000000008b, 0x8000000000008089, 0x8000000000008003,
				0x8000000000008002, 0x8000000000000080, 0x000000000000800a, 0x800000008000000a,
				0x8000000080008081, 0x8000000000008080, 0x0000000080000001, 0x8000000080008008
			};

			for (uint_fast8_t i = 0; i < 24; i++)
			{
				{
					uint64_t C[5];
					C[0] = A[0] ^ A[5] ^ A[10] ^ A[15] ^ A[20];
					C[1] = A[1] ^ A[6] ^ A[11] ^ A[16] ^ A[21];
					C[2] = A[2] ^ A[7] ^ A[12] ^ A[17] ^ A[22];
					C[3] = A[3] ^ A[8] ^ A[13] ^ A[18] ^ A[23];
					C[4] = A[4] ^ A[9] ^ A[14] ^ A[19] ^ A[24];
					uint64_t D[5];
					D[0] = C[4] ^ rotl(C[1], 1);
					D[1] = C[0] ^ rotl(C[2], 1);
					D[2] = C[1] ^ rotl(C[3], 1);
					D[3] = C[2] ^ rotl(C[4], 1);
					D[4] = C[3] ^ rotl(C[0], 1);
					v_xor(A, D, 5);
					v_xor(A + 5, D, 5);
					v_xor(A + 10, D, 5);
					v_xor(A + 15, D, 5);
					v_xor(A + 20, D, 5);
				}
				{
					const uint64_t t = rotl(A[1], 1);
					A[1] = rotr(A[6], 20);
					A[6] = rotl(A[9], 20);
					A[9] = rotr(A[22], 3);
					A[22] = rotr(A[14], 25);
					A[14] = rotl(A[20], 18);
					A[20] = rotr(A[2], 2);
					A[2] = rotr(A[12], 21);
					A[12] = rotl(A[13], 25);
					A[13] = rotl(A[19], 8);
					A[19] = rotr(A[23], 8);
					A[23] = rotr(A[15], 23);
					A[15] = rotl(A[4], 27);
					A[4] = rotl(A[24], 14);
					A[24] = rotl(A[21], 2);
					A[21] = rotr(A[8], 9);
					A[8] = rotr(A[16], 19);
					A[16] = rotr(A[5], 28);
					A[5] = rotl(A[3], 28);
					A[3] = rotl(A[18], 21);
					A[18] = rotl(A[17], 15);
					A[17] = rotl(A[11], 10);
					A[11] = rotl(A[7], 6);
					A[7] = rotl(A[10], 3);
					A[10] = t;
				}
				{
					uint64_t B[25];
					std::copy_n(A, 25, B);
					A[0] ^= ~B[1] & B[2];
					A[1] ^= ~B[2] & B[3];
					A[2] ^= ~B[3] & B[4];
					A[3] ^= ~B[4] & B[0];
					A[4] ^= ~B[0] & B[1];
					A[5] ^= ~B[6] & B[7];
					A[6] ^= ~B[7] & B[8];
					A[7] ^= ~B[8] & B[9];
					A[8] ^= ~B[9] & B[5];
					A[9] ^= ~B[5] & B[6];
					A[10] ^= ~B[11] & B[12];
					A[11] ^= ~B[12] & B[13];
					A[12] ^= ~B[13] & B[14];
					A[13] ^= ~B[14] & B[10];
					A[14] ^= ~B[10] & B[11];
					A[15] ^= ~B[16] & B[17];
					A[16] ^= ~B[17] & B[18];
					A[17] ^= ~B[18] & B[19];
					A[18] ^= ~B[19] & B[15];
					A[19] ^= ~B[15] & B[16];
					A[20] ^= ~B[21] & B[22];
					A[21] ^= ~B[22] & B[23];
					A[22] ^= ~B[23] & B[24];
					A[23] ^= ~B[24] & B[20];
					A[24] ^= ~B[20] & B[21];
				}
				A[0] ^= RC[i];
			}
		}
	protected:
		keccak_state() : offset(0)
		{
			Init();
		}

		void Init()
		{
			std::fill(A, A + 25, 0);
		}

		void Pad(uint_fast8_t p)
		{
			write(p);
			A[(block_size >> 3) - 1] ^= 0x8000000000000000;
			offset = 0;
		}

		void Fin(uint8_t* h, uint_fast8_t sz)
		{
			Transform();
			uint_fast8_t k = 0;
			while (sz > 7)
			{
				bconv<1, endianness::LE>::unpack(A[k], 8, h);
				k++;
				h += 8;
				sz -= 8;
			}
			if (sz != 0)
			{
				bconv<1, endianness::LE>::unpack(A[k], sz, h);
			}
		}
	public:
		static const uint_fast8_t block_size = 200 - 2 * HSZ;

		void Update(const uint8_t* v, std::size_t n)
		{
			for (std::size_t i = 0; i < n; i++)
			{
				write(v[i]);
				offset++;
				if (offset == block_size)
				{
					Transform();
					offset = 0;
				}
			}
		}
	};

	template<uint_fast8_t HSZ>
	class Keccak : public keccak_state<HSZ>
	{
	public:
		static const uint_fast8_t hash_size = HSZ;

		void Final(uint8_t* r)
		{
			this->Pad(0x01);
			this->Fin(r, HSZ);
			this->Init();
		}
	};

	typedef Keccak<28> Keccak_224;
	typedef Keccak<32> Keccak_256;
	typedef Keccak<48> Keccak_384;
	typedef Keccak<64> Keccak_512;
}

#endif
