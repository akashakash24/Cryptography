#include <iostream>
#include <cstdint>
#include <cstdlib>

#define N_L 200

#define L_BITS 32
#define N_MASK (2 * (1ul << (L_BITS - 1)) - 1)

#define BMASK(op, type)                            \
  node_t& operator op##=(const type& rhs) {          \
    data = (data op rhs.data) & N_MASK;       \
    return *this;                                       \
  }


typedef uint32_t mtype;

class node_t {
	public:
	mtype data;
	node_t() {
		data = 0;
	}
	int operator +(const node_t& rhs) {
		uint64_t temp1 = data;
		uint64_t temp2 = rhs.data;
		uint64_t temp3;
		temp3 = temp1 + temp2;
		data = temp3%(uint64_t(1000000000));
		temp3  =temp3/uint64_t((1000000000));
		return temp3;
	}
        int operator +(mtype num) {
                uint64_t temp1 = data;
                uint64_t temp2 = num;
                uint64_t temp3;
                temp3 = temp1 + temp2;
                data = temp3%(uint64_t(1000000000));
                temp3  =temp3/uint64_t((1000000000));
                return temp3;
        }

	int operator -(const node_t& rhs) {
		uint64_t temp1 = data;
		uint64_t temp2 = rhs.data;
		uint64_t temp3;
		int carry=0;
		if(temp1 >= temp2) {
			temp3 = temp1-temp2;
			carry= 0;
		}
		else {
			temp1 = 1000000000 + temp1;
			temp3 = temp1 - temp2;
			if(temp3 > 1000000000) {
				printf("something wrong in subtraction two obj\n");
			}
			carry = 1;
		}
		data = temp3;
		return carry;
	}

	int operator -(mtype num) {
		uint64_t temp1 = data;
		uint64_t temp2 = num;
		uint64_t temp3;
		int carry=0;
		if(temp1 >= temp2) {
			temp3 = temp1-temp2;
			carry= 0;
		}
		else {
			temp1 = 1000000000 + temp1;
			temp3 = temp1 - temp2;
			if(temp3 > 1000000000) {
				printf("something wrong in subtraction num\n");
			}
			carry = 1;
		}
		data = temp3;
		return carry;
	}

  BMASK(-, node_t)
  BMASK(*, node_t)

#define op_ol(op)                                                       \
  inline bool operator op(const node_t rhs) {                        \
    return data op rhs.data;                                          \
  }

  op_ol(==)
  op_ol(!=)
  op_ol(<)
  op_ol(>)
  op_ol(<=)
  op_ol(>=)
};



struct big_int_struct {
	bool sign;
	int num_nodes;
	node_t dnode[N_L];
};

uint32_t first_primes_list[]  = {
	  2,      3,      5,      7,     11,     13,     17,     19,     23, 29,
     31,     37,     41,     43,     47,     53,     59,     61,     67,     71,
     73,     79,     83,     89,     97,    101,    103,    107,    109,    113,
    127,    131,    137,    139,    149,    151,    157,    163,    167,    173,
    179,    181,    191,    193,    197,    199,    211,    223,    227,    229,
    233,    239,    241,    251,    257,    263,    269,    271,    277,    281,
    283,    293,    307,    311,    313,    317,    331,    337,    347,    349,
    353,    359,    367,    373,    379,    383,    389,    397,    401,    409,
    419,    421,    431,    433,    439,    443,    449,    457,    461,    463,
    467,    479,    487,    491,    499,    503,    509,    521,    523,    541,
    547,    557,    563,    569,    571,    577,    587,    593,    599,    601,
    607,    613,    617,    619,    631,    641,    643,    647,    653,    659,
    661,    673,    677,    683,    691,    701,    709,    719,    727,    733,
    739,    743,    751,    757,    761,    769,    773,    787,    797,    809,
    811,    821,    823,    827,    829,    839,    853,    857,    859,    863,
    877,    881,    883,    887,    907,    911,    919,    929,    937,    941,
    947,    953,    967,    971,    977,    983,    991,    997,   1009,   1013,
};
