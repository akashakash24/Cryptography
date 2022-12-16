// Assignment 03 - Elgamal Digital Signature Algorithm by Akash B

#include <stdio.h>
#include <string.h>
#include "elgamal_b.h"
#include <time.h>

#define DIGIT_COUNT 40// Number of digits with which prime should be generated

#define NUM1 "914143712018834"
#define BIGNUM_PRIME "2253609293993293491003864950811148391512789664455203286018695648270804314878632486267317024143143563405902451996579501967942985694528361263706222065165853811"
#define PRIM_ELE "3322101110255137023866162329166881894388243281200274776232442580439119579428981943068645026208334191"
int non_dynamic_entry = 0; // set this val to 1 to give own user input for large prime and primitive root else statically generated using miller rabin test
#define MESSAGE "Elgamal encryption by Akash" // Message to hash and sign
#define BUF_SIZE 4096

// Module Init
int init_big_int(big_int_struct *_ptr_) {
	_ptr_->sign = 0;
	_ptr_->num_nodes = 1;
}

// Module Reset
int big_int_reset(big_int_struct *_ptr_) {
	int i;
	_ptr_->num_nodes = 1;
	_ptr_->sign = 0;
	for(i = 0; i < N_L; i++) {
		_ptr_->dnode[i].data = 0;
	}
}

// Handle Nodes
int big_int_handle_n_nodes(big_int_struct *_ptr_) {
	int i = 0;
	for(i =0 ; i < N_L; i++) {
		if(i == N_L - 1) {
			_ptr_->num_nodes = 1;
			return 0;
		}
		if(_ptr_->dnode[N_L - 1 - i].data) {
			_ptr_->num_nodes = N_L - i;
			return 0 ;
		}
	}
}


// Logic to display BigNum
int display_BigNum(big_int_struct *_ptr_) {
	if(_ptr_->sign) {
		printf("-");
	}
	for(int i = _ptr_->num_nodes - 1; i >=0; i--) {
		if (i == _ptr_->num_nodes - 1) {
			printf("%u", _ptr_->dnode[i].data);
		}
		else {
			printf("%09u", _ptr_->dnode[i].data);
		}
	}
	printf("\n");
}

int big_int_modular_mult_quick(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *mod,big_int_struct *cp);
int big_int_cmp(big_int_struct *a_val, big_int_struct *b_val);

// Logic to convert string to number
int string2num(big_int_struct *_ptr_, char *str) {
	uint64_t temp =0,dml=1;
	int s_length = 0;
	int i,j;
	s_length = strlen(str);
	for(i = s_length -1, j = 1 ; i >= 0; i--, j++) {
		if(str[i] == '-') {
			continue;
		}
		if(j == 1 || (j%10 != 0)) {
			temp = (dml * (str[i] - '0')) + temp;
			dml = dml * 10;
		}
		else {
			_ptr_->dnode[_ptr_->num_nodes-1].data = temp;
			_ptr_->num_nodes++;
			temp  = str[i] - '0';
			dml  = 10;
			j=1;
		}
	}
	if(str[0] == '-') {
		_ptr_->sign = 1;
	}
	_ptr_->dnode[_ptr_->num_nodes-1].data = temp;
}

// Logic to subtract
int big_int_sub(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	int n_max;
	int i;
	mtype carry;

	if(big_int_cmp(a_val, b_val) == -1) {
		printf("Operation Subtraction : A < B %s\n", __func__);
		exit(1);
	}
	carry =0;
	*cp = *a_val;
	//Assuming a to be always greater than b
	for(i = 0; i < a_val->num_nodes; i++ ) {
		carry = cp->dnode[i] - carry;
		carry = cp->dnode[i] - b_val->dnode[i];
	}
	big_int_handle_n_nodes(cp);
}

// Logic to re order nodes
int big_int_order_n(big_int_struct *_ptr_) {
	mtype temp_var;
	int i;
	for(i = 0; i <= _ptr_->num_nodes/2; i++) {
		temp_var = _ptr_->dnode[i].data;
		_ptr_->dnode[i].data = _ptr_->dnode[_ptr_->num_nodes-i -1].data;
		_ptr_->dnode[_ptr_->num_nodes-i - 1].data = temp_var;
	}
}

// Logic to Compare vals
int big_int_cmp(big_int_struct *a_val, big_int_struct *b_val) {
	int i;
	for(i = 0; i < N_L; i++) {
		if(a_val->dnode[N_L - 1 - i].data >
		   b_val->dnode[N_L - 1 -i].data) {
			return 1;
		}
		else if(a_val->dnode[N_L - 1 - i].data <
			b_val->dnode[N_L - 1 -i].data) {
			return -1;
		}
	}
	return 0;
}

// Logic for addition arithmetic
int big_int_add(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	int n_max,i;
	mtype carry;

	if(a_val->num_nodes > b_val->num_nodes) {
		n_max = a_val->num_nodes;
	} else {
		n_max = b_val->num_nodes;
	}
	carry =0;
	*cp = *a_val;
	for(i = 0; i < n_max ; i++ ) {
		carry = cp->dnode[i] + carry;
		carry = cp->dnode[i] + b_val->dnode[i];
	}
	if(carry) {
		cp->dnode[n_max].data = carry;
	} else {
	}
	big_int_handle_n_nodes(cp);
}

// Test API
int test_addition(big_int_struct *a_val, big_int_struct *b_val) {
	int n_max;
	int i;
	mtype carry;

	if(a_val->num_nodes > b_val->num_nodes) {
		n_max = a_val->num_nodes;
	} else {
		n_max = b_val->num_nodes;
	}
	carry =0;
	for(i = 0; i < n_max ; i++ ) {
		carry = a_val->dnode[i] + carry;
		carry = a_val->dnode[i] + b_val->dnode[i];
	}
	if(carry) {
		a_val->dnode[n_max].data = carry;
	} else {
	}
	big_int_handle_n_nodes(a_val);
}

// Check for zero
int is_zero(big_int_struct *a_val) {
	if(a_val->num_nodes == 1 && a_val->dnode[0].data == 0) {
		return 1;
	}
	return 0;
}

// check if one
int is_one(big_int_struct *a_val) {
	if(a_val->num_nodes == 1 && a_val->dnode[0].data == 1) {
		return 1;
	}
	return 0;
}

// Test for Multiplication
int test_mul(big_int_struct *a_val, big_int_struct *b_val) {
	int i;
	big_int_struct temp;
	big_int_struct temp2;
	big_int_struct temp3;
	temp = *b_val;
	if(is_zero(a_val) || is_zero(b_val)) {
		printf("%s a_val or b_val is zero in mulitpl\n", __func__);
		big_int_reset(a_val);
		return 0;
	}
	init_big_int(&temp2);
	init_big_int(&temp);
	init_big_int(&temp3);
	temp2.dnode[0].data = 1;
	temp3 = *a_val;
	big_int_sub(b_val, &temp2, &temp);
	while(!is_zero(&temp)) {
		test_addition(&temp3, a_val);
		big_int_sub(&temp, &temp2, &temp);
	}
	*a_val = temp3;
}

// Logic for division by 2

int div_2(big_int_struct *a_val) {
	int carry = 0;
	unsigned long long int temp_val;
	int temp;
	int i;
	for(i = 0 ; i < a_val->num_nodes; i++) {
		temp = a_val->dnode[a_val->num_nodes - i - 1].data%2;
		temp_val  = ((carry * 1000000000) + a_val->dnode[a_val->num_nodes - i -1].data)/ 2;
		a_val->dnode[a_val->num_nodes - i - 1].data = temp_val;
		carry = temp;
	}
	big_int_handle_n_nodes(a_val);
}

// Logic for handling large integer modulus 
int big_int_mod(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	struct big_int_struct base;
	struct big_int_struct temp;
	struct big_int_struct res;
	struct big_int_struct add_op;
	struct big_int_struct m2;
	struct big_int_struct t_b;
	init_big_int(&base);
	init_big_int(&temp);
	init_big_int(&res);
	init_big_int(&add_op);
	init_big_int(&m2);
	init_big_int(&t_b);
	m2.dnode[0].data = 2;

	if(is_zero(a_val)) {
		big_int_reset(cp);
		return 0;
	}
	if(is_zero(b_val)) {
		printf("%s Value is zero so can't perform modulus \n", __func__);
		big_int_reset(cp);
		return 0;
	}
	switch(big_int_cmp(a_val,b_val)) {
	case 0:
		//both are equal
		big_int_reset(cp);
		return 0;
		break;
	case -1:
		*cp = *a_val;
		return 0;
	}
	// a is greater than b
	temp = *b_val;
	while(big_int_cmp(&temp, b_val) >= 0) {
		big_int_add(&base, &temp, &add_op);
		while(big_int_cmp(&add_op, a_val) == -1) {
			test_mul(&temp, &m2);
			big_int_add(&base, &temp, &add_op);
		}
	if (big_int_cmp(&temp, a_val) == 0) {
		big_int_reset(cp);
		return 0;
	}
	div_2(&temp);
	if (big_int_cmp(&temp, b_val) == -1) {
		break;
	}
	big_int_add(&base, &temp, &add_op);

		switch(big_int_cmp(&add_op, a_val)) {
		case 0:
			big_int_reset(cp);
			return 0;
			break;
		case -1:
			base = add_op;
			break;
		}
	}
	big_int_sub(a_val, &base, cp);
}

// Test for modulus 
int test_mod(big_int_struct *a_val, big_int_struct *mod) {
	struct big_int_struct res;
	init_big_int(&res);
	big_int_mod(a_val, mod, &res);
	*a_val = res;
}

// Test for mul
int test_mul(big_int_struct *a_val, int num) {
	struct big_int_struct res;
	init_big_int(&res);
	res.dnode[0].data = num;
	test_mul(a_val, &res);
}

// Test fast multiplication
int test_fast_mul_(big_int_struct *a_val, uint64_t num) {
	struct big_int_struct res;
	init_big_int(&res);
	uint64_t  carry;
	uint64_t temp;
	int i;

	if(is_zero(a_val) || num ==0) {
		big_int_reset(a_val);
		return 0;
	}
	if(num ==1) {
		return 0;
	}
	carry = 0;
	for(i = 0; i < a_val->num_nodes; i++) {
		temp = (num * a_val->dnode[i].data + carry);
		a_val->dnode[i].data = temp%uint64_t(1000000000);
		carry = temp/uint64_t(1000000000);
	}
	a_val->dnode[i].data = carry;
	big_int_handle_n_nodes(a_val);
}

// Test fast multiplication
int test_fast_mul_2(big_int_struct *a_val, uint64_t num, big_int_struct *cp) {
	struct big_int_struct res;
	init_big_int(&res);
	uint64_t  temp;
	struct big_int_struct a_val_temp;
	int i;
	uint64_t carry;

	init_big_int(&a_val_temp);
	a_val_temp = *a_val;

	if(is_zero(a_val) || num ==0) {
		big_int_reset(cp);
		return 0;
	}
	if(num == 1) {
		*cp = *a_val;
		return 0;
	}
	carry = 0;
	for(i = 0; i < a_val_temp.num_nodes; i++) {
		temp = (num * a_val_temp.dnode[i].data + carry);
		a_val_temp.dnode[i].data = temp%uint64_t(1000000000);
		carry = temp/uint64_t(1000000000);
	}
	a_val_temp.dnode[i].data = carry;
	big_int_handle_n_nodes(&a_val_temp);
	*cp = a_val_temp;
}

int big_int_mul_mod_fast(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *mod, big_int_struct *cp) {
	struct big_int_struct b_k;
	struct big_int_struct res;
	struct big_int_struct f_res;
	struct big_int_struct a_val_temp;
	struct big_int_struct *a_ptr_;
	struct big_int_struct *b_ptr_;
	uint64_t temp1;
	uint64_t temp2;
	uint64_t temp3;
	uint64_t  m_factor;
	int i;

	init_big_int(&b_k);
	init_big_int(&res);
	init_big_int(&a_val_temp);
	init_big_int(&f_res);

	a_val_temp = *a_val;
	b_k = *b_val;

	test_mod(&a_val_temp,mod);
	test_mod(&b_k, mod);

	a_ptr_ = &a_val_temp;
	b_ptr_ = &b_k;

	if(is_zero(&a_val_temp) || is_zero(&b_k)) {
		big_int_reset(cp);
		return 0;
	}
	if(big_int_cmp(&a_val_temp, &b_k) == -1) {
		a_ptr_ = &b_k;
		b_ptr_ = &a_val_temp;
	}
	m_factor = 1;
	for(i = 0; i < b_ptr_->num_nodes; i++) {
		test_fast_mul_2(&a_val_temp, b_ptr_->dnode[i].data , &res);
		test_fast_mul_(&f_res, m_factor);
		test_mod(&f_res, mod);
		test_addition(&f_res, &res);
		test_mod(&f_res, mod);
		m_factor =1000000000;
	}
	*cp = f_res;
}

int big_int_mul_fast(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	struct big_int_struct b_k;
	struct big_int_struct res;
	struct big_int_struct f_res;
	struct big_int_struct a_val_temp;
	struct big_int_struct *a_ptr_;
	struct big_int_struct *b_ptr_;
	uint64_t temp1;
	uint64_t temp2;
	uint64_t temp3;
	uint64_t  m_factor;
	int i;

	init_big_int(&b_k);
	init_big_int(&res);
	init_big_int(&a_val_temp);
	init_big_int(&f_res);

	a_val_temp = *a_val;
	b_k = *b_val;

	a_ptr_ = &a_val_temp;
	b_ptr_ = &b_k;

	if(is_zero(&a_val_temp) || is_zero(&b_k)) {
		big_int_reset(cp);
		return 0;
	}

	if(big_int_cmp(&a_val_temp, &b_k) == -1) {
		a_ptr_ = &b_k;
		b_ptr_ = &a_val_temp;
	}
	m_factor = 1;
	for(i = 0; i < b_ptr_->num_nodes; i++) {
		test_fast_mul_2(a_ptr_, b_ptr_->dnode[b_ptr_->num_nodes-1-i].data , &res);
		test_fast_mul_(&f_res, m_factor);
		test_addition(&f_res, &res);
		m_factor =1000000000;
	}
	*cp = f_res;

}

// handling large modulus
int big_int_mul_mod_fast_3arg(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *mod) {
	struct big_int_struct res;
	init_big_int(&res);
	big_int_modular_mult_quick(a_val, b_val, mod, &res);
	*a_val = res;
	return 0;
}

// handle power mod 
int big_int_mod_power(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *mod, big_int_struct *cp) {
	struct big_int_struct res;
	struct big_int_struct a_val_temp;
	struct big_int_struct b_k;
	big_int_reset(&res);
	init_big_int(&a_val_temp);
	init_big_int(&b_k);

	a_val_temp = *a_val;
	res.dnode[0].data = 1;
	test_mod(&a_val_temp, mod);
	if(is_zero(mod)) {
		printf("mod is zero : %s\n", __func__);
		exit(1);
		return 0;
	}

	if(is_zero(a_val)) {
		if(is_zero(b_val)) {
			test_mod(&res, mod);
			*cp = res;
			return 0;
		}
		*cp = *a_val;
		return 0;
	}
	if(is_one(a_val)) {
		*cp = a_val_temp;
		return 0;
	}
	if(is_one(b_val)) {
		*cp = a_val_temp;
		return 0;
	}
	if(is_zero(b_val)) {
		test_mod(&res, mod);
		*cp = res;
		return 0;
	}
	b_k = *b_val;
	while(!is_zero(&b_k)) {
		if(b_k.dnode[0].data & 1) {
			big_int_mul_mod_fast_3arg(&res, &a_val_temp, mod);
		}
		div_2(&b_k);
		big_int_mul_mod_fast_3arg(&a_val_temp, &a_val_temp, mod);
	}
	*cp = res;
}

// Faster multiplication
int big_int_modular_mult_quick(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *mod, big_int_struct *cp) {
	struct big_int_struct b_k;
	struct big_int_struct res;
	struct big_int_struct f_res;
	struct big_int_struct a_val_temp;
	struct big_int_struct *a_ptr_;
	struct big_int_struct *b_ptr_;
	uint64_t temp1;
	uint64_t temp2;
	uint64_t temp3;
	uint64_t  m_factor;
	int i;

	init_big_int(&b_k);
	init_big_int(&res);
	init_big_int(&a_val_temp);
	init_big_int(&f_res);

	a_val_temp = *a_val;
	b_k = *b_val;

	a_ptr_ = &a_val_temp;
	b_ptr_ = &b_k;

	if(is_zero(&a_val_temp) || is_zero(&b_k)) {
		big_int_reset(cp);
		return 0;
	}

	if(is_zero(mod)) {
		printf("something wrong mod is zero %s\n", __func__);
		exit(1);
	}

	if(big_int_cmp(&a_val_temp, &b_k) == -1) {
		a_ptr_ = &b_k;
		b_ptr_ = &a_val_temp;
	}
	m_factor = 1;
	for(i = 0; i < b_ptr_->num_nodes; i++) {
		test_fast_mul_2(a_ptr_, b_ptr_->dnode[b_ptr_->num_nodes-1-i].data , &res);
		test_fast_mul_(&f_res, m_factor);
		test_addition(&f_res, &res);
		test_mod(&f_res, mod);
		m_factor =1000000000;
	}
	*cp = f_res;

}

int is_four(big_int_struct *a_val) {
	if(a_val->num_nodes == 1 && a_val->dnode[0].data == 4) {
		return 1;
	}
	return 0;
}
int big_int_sub_test(struct big_int_struct *a_val, struct big_int_struct *b_val) {
	struct big_int_struct res;
	init_big_int(&res);

	big_int_sub(a_val, b_val, &res);
	*a_val = res;
	return  0;
}

// Miller Rabin Test
int big_int_Miller_Rabin_Test(struct big_int_struct *dp, struct big_int_struct *np) {
	struct big_int_struct val_4,temp,temp2,val_2,val_1,a,x,num_min_1,temp_res;
	int t= 0;
	init_big_int(&val_4);
	init_big_int(&temp);
	init_big_int(&temp2);
	init_big_int(&val_1);
	init_big_int(&val_2);
	init_big_int(&a);
	init_big_int(&x);
	init_big_int(&num_min_1);
	init_big_int(&temp_res);

	val_2.dnode[0].data = 2;
	val_1.dnode[0].data = 1;
	a = val_2;
	temp2 = *np;
	val_4.dnode[0].data = 4;
	big_int_sub_test(&temp2, &val_4);

	string2num(&temp, (char*)NUM1);

	test_mod(&temp, &temp2);
	test_addition(&a, &temp);
	big_int_mod_power(&a, dp, np, &x);
	num_min_1 = *np;
	big_int_sub_test(&num_min_1, &val_1);
	if(is_one(&x) || (big_int_cmp(&x, &num_min_1) == 0)) {
		return 1;
	}
	while(big_int_cmp(dp, &num_min_1) != 0) {
		big_int_modular_mult_quick(&x,&x,np, &temp_res);
		x = temp_res;
		test_mul(dp, 2);
		if(is_one(&x)) {
			return 0;
		}
		if(big_int_cmp(&x, &num_min_1) == 0) {
			return 1;
		}
	}
	return 0;
}
// check for prime
int big_int_is_prime(big_int_struct *a_val, int num) {
	struct big_int_struct d_temp;
	struct big_int_struct val_1;
	init_big_int(&d_temp);
	init_big_int(&val_1);

	val_1.dnode[0].data = 1;

	if(is_one(a_val) || is_zero(a_val)) {
		return 0;
	}
	if(is_four(a_val)) {
		return 0;
	}
	big_int_sub(a_val, &val_1, &d_temp);
	while(d_temp.dnode[0].data % 2 == 0) {
		div_2(&d_temp);
	}
	big_int_Miller_Rabin_Test(&d_temp, a_val);
}

// Quick check for prime
int is_prime_quick_check(big_int_struct *a_val) {
	struct big_int_struct temp;
	struct big_int_struct temp2;
	int i;
	init_big_int(&temp2);
	for(i = 0; i < sizeof(first_primes_list)/sizeof(first_primes_list[0]); i++) {
		temp = *a_val;
		temp2.dnode[0].data = first_primes_list[i];
		test_mod(&temp, &temp2);
		if(is_zero(&temp)) {
			return 0;
		}
	}

	return 1;
}

// Check if GCD is 1
int big_int_is_gcd_1(struct big_int_struct *a_val, struct big_int_struct *b_val) {
	struct big_int_struct a_val_temp;
	struct big_int_struct b_k;
	struct big_int_struct temp;
	a_val_temp = *a_val;
	b_k = *b_val;

		while(!is_zero(&a_val_temp)) {
			temp = a_val_temp;
			big_int_mod(&b_k,&a_val_temp,&a_val_temp);
			b_k = temp;
		}
		if(is_one(&b_k)) {
			return 1;
		}
		return 0;
}

// Random num gen
int generate_random_number(struct big_int_struct *a_val, int num_digits) {
	int i = 0;
	int j;
	while(num_digits > 0) {
		a_val->dnode[i].data = (rand())%(uint32_t(1000000000));
		num_digits = num_digits - 9;
		i++;
	}
	big_int_handle_n_nodes(a_val);
}
// Find kE
int big_int_find_ephermal_key(big_int_struct *a_val, big_int_struct *eph_key) {
	struct big_int_struct val_1;
	struct big_int_struct temp;
	struct big_int_struct temp2;
	init_big_int(&val_1);
	init_big_int(&temp);
	init_big_int(&temp2);

	val_1.dnode[0].data = 1;
	temp = *a_val;
	big_int_sub_test(&temp, &val_1);
	while(1) {
		generate_random_number(&temp2, DIGIT_COUNT-1);
		if(big_int_is_gcd_1(&temp, &temp2)) {
			*eph_key = temp2;
			return 0;
		}
		big_int_reset(&temp2);
	}
}
//Sign handling
int big_int_set_sign(big_int_struct *a_val) {
	a_val->sign = 1;
}

int big_int_toggle_sign(big_int_struct *a_val){
	a_val->sign = !a_val->sign;
}

int big_int_clear_sign(big_int_struct *a_val) {
	a_val->sign = 0;
}

// Nomal Mul
int normal_multiply(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	big_int_mul_fast(a_val,b_val,cp);
	if(a_val->sign != b_val->sign) {
		big_int_set_sign(cp);
	}
	else {
		big_int_clear_sign(cp);
	}
}
// Nomal add
int normal_add(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	if(a_val->sign == 0 && b_val->sign == 0) {
		big_int_add(a_val, b_val, cp);
	}
	else if (a_val->sign == 1 && b_val->sign == 1){
		big_int_add(a_val, b_val, cp);
		big_int_set_sign(cp);
	}
	else {
		switch(big_int_cmp(a_val, b_val)) {
		case 1:
			// a is greater than b
			if(a_val->sign == 0 && b_val->sign == 1) {
				big_int_sub(a_val,b_val, cp);
				big_int_clear_sign(cp);
			}
			else if(a_val->sign == 1 && b_val->sign == 0) {
				big_int_sub(a_val,b_val,cp);
				big_int_set_sign(cp);
			}
			else {
				printf("Problem with general addition\n");
				exit(1);
			}
			break;
		case -1:
			// b is greater than a
			if(a_val->sign == 0 && b_val->sign == 1) {
				big_int_sub(b_val,a_val,cp);
				big_int_set_sign(cp);
			}
			else if(a_val->sign == 1 && b_val->sign == 0) {
				big_int_sub(b_val,a_val,cp);
				big_int_clear_sign(cp);
			}
			else {
				printf("something wrong in gen add\n");
				exit(1);
			}
			break;
		case 0:
			big_int_reset(cp);
			big_int_clear_sign(cp);
			break;
		deafult:
			printf("Cmp issue\n");
			exit(1);
		}
	}
}
// Quotient calc
int big_int_div_quotient(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	struct big_int_struct quo;
	struct big_int_struct val_1;
	struct big_int_struct b_k;
	init_big_int(&b_k);
	init_big_int(&quo);
	init_big_int(&val_1);

	val_1.dnode[0].data = 1;
	if(is_zero(a_val)) {
		big_int_reset(cp);
		return 0;
	}
	if(is_zero(b_val)) {
		printf("%s b_val is zero cant div \n", __func__);
		big_int_reset(cp);
		exit(1);
	}
	//new code in division
	if(is_one(b_val)) {
		*cp = *a_val;
		return 0;
	}
	switch(big_int_cmp(a_val,b_val)) {
	case 0:
		//both are equal
		big_int_reset(cp);
		cp->dnode[0].data =1;
		if(a_val->sign != b_val->sign) {
			cp->sign = 1;
		}
		return 0;
		break;
	case -1:
		big_int_reset(cp);
		return 0;
	}
	// a is greater than b
	b_k = *b_val;
	while(big_int_cmp(&b_k, a_val) == -1 || big_int_cmp(&b_k, a_val) == 0) {
		test_addition(&quo, &val_1);
		test_addition(&b_k, b_val);
	}
	*cp = quo;
		if(a_val->sign != b_val->sign) {
			cp->sign = 1;
		}

}

int modinverse(big_int_struct *a_val, big_int_struct *b_val, big_int_struct *cp) {
	big_int_struct a_val_temp;
	big_int_struct b_k;
	big_int_struct val_1;
	big_int_struct x_temp;
	big_int_struct y_temp;
	big_int_struct quo;
	big_int_struct t;
	big_int_struct temp2;

	init_big_int(&t);
	init_big_int(&a_val_temp);
	init_big_int(&b_k);
	init_big_int(&val_1);
	init_big_int(&x_temp);
	init_big_int(&y_temp);
	init_big_int(&quo);
	init_big_int(&temp2);

	val_1.dnode[0].data = 1;

	x_temp.dnode[0].data = 1;

	 if(is_one(b_val)) {
		big_int_reset(cp);
		return 0;
	}
	a_val_temp = *a_val;
	b_k = *b_val;

	while(big_int_cmp(&a_val_temp, &val_1) == 1) {
		big_int_reset(&quo);
		big_int_div_quotient(&a_val_temp,&b_k, &quo);
		t = b_k;
		big_int_mod(&a_val_temp, &b_k, &b_k);
		a_val_temp = t;
		t = y_temp;
		normal_multiply(&quo, &y_temp, &temp2);
		big_int_toggle_sign(&temp2);
		normal_add(&x_temp, &temp2, &y_temp);
		x_temp = t;
	}
	if(x_temp.sign == 1) {
		big_int_reset(&temp2);
		normal_add(&x_temp, b_val, &temp2);
	}
	else {
		temp2 = x_temp;
	}
	*cp = temp2;
}
// Get prime value
int big_int_get_prime(big_int_struct *l_p, int num_digits) {
	struct big_int_struct a;
	init_big_int(&a);

	while(1) {
		generate_random_number(&a, num_digits);
		a.dnode[0].data = (a.dnode[0].data | 1);
		if(is_prime_quick_check(&a)) {
			printf("FAST CHECK : Prime Number is passing\n");
			if (big_int_is_prime(&a,1)) {
				printf("Found a prime\n");
				break;
			}
		}
		else {
			printf("FASK CHECK FAILED : redo random number generation\n");
		}
	}
	*l_p = a;
}

// Private key
int big_int_private_key_gen(big_int_struct *priv_key) {
	generate_random_number(priv_key, DIGIT_COUNT/2);
}
// Beta calculation
int big_int_compute_beta(big_int_struct *l_p, big_int_struct *prim_ele, big_int_struct
*priv_key, big_int_struct *beta) {
	big_int_mod_power(prim_ele, priv_key, l_p, beta);
}
// Key gen for elgamal signing
int Find_Key_To_Sign(big_int_struct *l_p, big_int_struct *prim_ele, big_int_struct
*priv_key, big_int_struct *beta) {
	if(non_dynamic_entry ==0) {
		big_int_get_prime(l_p,DIGIT_COUNT);
		big_int_get_prime(prim_ele,DIGIT_COUNT/2);
	}
	else {
		string2num(l_p, (char*)BIGNUM_PRIME);
		string2num(prim_ele, (char*)PRIM_ELE);
	}

	printf("Generating private key\n");
	big_int_private_key_gen(priv_key);
	printf("Calcualte beta : \n");
	big_int_compute_beta(l_p, prim_ele, priv_key, beta);

}
//  Sign generation
int Elgamal_Sign(big_int_struct *l_p, big_int_struct *eph_key, big_int_struct *prim_ele, big_int_struct
*priv_key, big_int_struct *signature, big_int_struct *r, big_int_struct *msg) {
	big_int_struct q,val_1,k_inv,temp2,temp3,temp4,msg_temp;


	init_big_int(&val_1);
	init_big_int(&q);
	init_big_int(&temp2);
	init_big_int(&temp4);
	init_big_int(&temp3);
	val_1.dnode[0].data = 1;

	printf("Calculating ephermal key : \n");
	big_int_find_ephermal_key(l_p, eph_key);
	printf("Calculating r : \n");
	big_int_mod_power(prim_ele, eph_key, l_p, r);
	big_int_sub(l_p, &val_1, &q);
	printf("Calculating kE inverse : \n");
	modinverse(eph_key, &q, &k_inv);
	printf("eph key inverse \n");
	display_BigNum(&k_inv);
	big_int_mul_fast(priv_key, r, &temp2);
	test_mod(&temp2,&q);
	big_int_set_sign(&temp2);
	msg_temp = *msg;
	test_mod(&msg_temp,&q);
	normal_add(&msg_temp, &temp2, &temp3);
	if(temp3.sign ==1) {
		normal_add(&temp3, &q, &temp4);
	}
	else {
		temp4 = temp3;
	}
	printf("temp4:");
	display_BigNum(&temp4);
	printf("q : ");
	display_BigNum(&q);
	printf("Calculating  signature : \n");
	big_int_modular_mult_quick(&temp4, &k_inv, &q, signature);
}

// shamir's trick

int64_t shamirsTrick(int64_t  alpha,int64_t  beta,int64_t  u1,int64_t  u2,int64_t  mod){
		// ya= alpha ^ s1 * s1 ^ s2 mod q

        int64_t  r = 1;

        int64_t  preComputeTable[4] = {1,beta,alpha,alpha*beta};
        
        	/*
				----------
				x  y   OP
				0  0   1
				0  1   y
				1  0   x
				1  1   xy
				----------
			*/

        int64_t  i = 63;
        int64_t  binary_u1[64];
        int64_t  binary_u2[64];

        for(int i=63;i>=0;i--) binary_u1[i] = 0;
        for(int i=63;i>=0;i--) binary_u2[i] = 0;

		// Fill array MSB to LSB
        while(u1){

                binary_u1[i] = u1%2;
                u1 = u1/2;
                i--;
        }

        i=63;
        while(u2){

                binary_u2[i] = u2%2;
                u2 = u2/2;
                i--;
        }



        for(int64_t  i=0;i<=63;i++){

                r = (r%mod * r%mod)%mod;
                int64_t  temp = (2*binary_u1[i]) + (1*binary_u2[i]);
				// Fetch index from precompute array
                r = (r%mod * preComputeTable[temp])%mod;

        }
        r = r%mod;
        return r;

}

// Elgamal verification 

// 	v2 = (beta)^r  * (r)^s
// v1= alpha power m mod q

int Elgamal_Verification_Algorithm(big_int_struct *l_p, big_int_struct *beta,
big_int_struct *r, big_int_struct *signature, big_int_struct *prim_ele, big_int_struct
*msg) {
	big_int_struct temp1;
	big_int_struct temp2;
	big_int_struct temp3;
	big_int_struct t;
	big_int_struct res;

	init_big_int(&temp1);
	init_big_int(&temp2);
	init_big_int(&temp3);
	init_big_int(&t);
	init_big_int(&res);
	printf("Calculating (beta^r)mod(p)\n");
	big_int_mod_power(beta, r, l_p, &temp1);
	printf("Calculating (r^s)mod(p)\n");
	big_int_mod_power(r, signature, l_p, &temp2);
	printf("computing t = (beta^r)*(r^sig)mod(p)) \n");
	big_int_modular_mult_quick(&temp1, &temp2, l_p, &t);
	printf("t : ");
	display_BigNum(&t);
	printf("computing t = prim_ele^x : \n");
	big_int_mod_power(prim_ele, msg, l_p, &res);
	printf("t from alpha^x : ");
	display_BigNum(&res);

	if(big_int_cmp(&t , &res) == 0) {
		printf("The Signature is a Valid signature\n");
	} else {
		printf("The Signature is an Invalid signature\n");
	}
}

int convert_msg_to_ascii(const char *p, char *ascii_str) {
	int len = 0;
	for(int i = 0; i < strlen(p); i++) {
		len += snprintf(ascii_str+len, BUF_SIZE - len, "%hu", p[i]);
	}
}

// Driver Code
int main(int argc, char *argv[]) {
	struct big_int_struct a,b,c,n,l_p,eph_key,prim_ele,r,priv_key,beta,signature,msg;
	char msg_string[BUF_SIZE] = {0};
	init_big_int(&a);
	init_big_int(&b);
	init_big_int(&c);
	init_big_int(&n);
	init_big_int(&eph_key);
	init_big_int(&l_p);
	init_big_int(&prim_ele);
	init_big_int(&priv_key);
	init_big_int(&beta);
	init_big_int(&signature);
	init_big_int(&r);
	init_big_int(&msg);

	srand(time(0));
	clock_t begin = clock();
	convert_msg_to_ascii(MESSAGE, msg_string);
	string2num(&msg, msg_string);
	printf("Message String : %s\n", msg_string);
	display_BigNum(&msg);

	Find_Key_To_Sign(&l_p, &prim_ele, &priv_key, &beta);
	printf("Large prime : ");
	display_BigNum(&l_p);
	printf("Primitive element : ");
	display_BigNum(&prim_ele);
	printf("Private key : ");
	display_BigNum(&priv_key);
	printf("Beta : ");
	display_BigNum(&beta);

	Elgamal_Sign(&l_p, &eph_key, &prim_ele, &priv_key,
			  &signature, &r, &msg);
	printf("kE : ");
	display_BigNum(&eph_key);
	printf("r  : ");
	display_BigNum(&r);
	printf("signature : ");
	display_BigNum(&signature);
	printf("msg : ");
	display_BigNum(&msg);

	Elgamal_Verification_Algorithm(&l_p, &beta, &r, &signature, &prim_ele,
&msg);
	clock_t end = clock();
	double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
	printf("Total Execution  time : %f\n", time_spent);
	return 0;
}
