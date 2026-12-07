/* This C programm is to set, clear, Toggle a bit position */

#include <stdio.h>

#define BIT(k) (1U << (k))
#define setbit(v,k) ((v) |= BIT(k))
#define clearbit(v,k) ((v) &= ~BIT(k))
#define togglebit(v,k) ((v) ^= BIT(k))
#define getbit(v,k) (( (v) >> (k)) & 1U)

/* This function is to extract a bitfield [high:low] from a 32 bit register */

uint32_t extract_bitfied(uint32_t reg, uint8_t high, uint8_t low){
	uint8_t width = high - low +1;
	uint32_t mask = ((width == 32)? 0xFFFFFFFFU : (1U << (width) - 1U));
	uint32_t res = (reg >> low) && mask;
	return res;
}

/* This function is to inset a bitfield [high:low] into a 32 bit register */

uint32_t insert_bitfield(uint32_t reg, uint8_t val, uint32_t high, uint32_t low){
	uint8_t width = high - low + 1;
	uint32_t mask = (width == 32)?0xFFFFFFFFU:((1U << width)-1U);
	reg &= ~(mask << low);
	reg |=((val & mask) << low);
	return reg;
}

/* This function is to reverse all the bits in the given 32 bit register */

uint32_t reversebits(uint32_t x){
	x = (x >> 16) | (x << 16);
	x = ((x & 0xFF00FF00U)>>8) | ((x & 0x00FF00FFU)<<8);
	x = ((x & 0xF0F0F0F0U)>>4) | ((x & 0x0F0F0F0FU)<<4);
	x = ((x & 0xCCCCCCCCU)>>2) | ((x & 0x33333333U)<<2);
	x = ((x & 0xAAAAAAAAU)>>1) | ((x & 0x55555555U)<<1);
	return x;
}

/* This function is to count the number of set bits in a 32 bit register */

int countsetbits(uint32_t x){
	int count =0;
	while(x){
		x = x & (x-1);
		count++;
	}
	return count;
}

int countsetbits_iterativewise(uint32_t x){
	int count = 0,t=0;
	while(x){
		t = x&1U;
		x = x>>1;
		if(t==1)
			count++;
	}
	return count;
}

/* This function is to swap two variable without temp variable */

uint32_t swap(uint32_t *a, uint32_t *b){
	if(a==b)
		return;
	*a = *a ^ *b;
	*b = *b ^ *a;
	*a = *a ^ *b;
}

/* This function is to convert a littel endian into Big endian */

uint32_t little_to_big_endian(uint32_t x){
	return  ((x & 0xFF000000U) >> 24 ) |
			((x & 0x00FF0000U) >> 8 )  |
			((x & 0x0000FF00U) << 8 )  |
			((x & 0x000000FFU) <<24 );
}

/* This function is to swap even and odd bits */

uint32_t swapevenodbits(uint32_t reg){
	return (((x & 0x55555555U) << 1) | ((x & 0xAAAAAAAAU) >> 1));
}

/* This function is to isolate the rightmost set bit */

int isolate_rightmost_setbit(uint32_t reg){
	if(reg == 0) return 0;
	int count =0;
	while((reg & 1U)==0){
		count++;
		reg = reg >> 1;
	}
	return count;
}

/* This function add new numbers without plus operation */

uint32_t add_withoutplus(uint32_t a, uint32_t b){
	while(b!=0){
		uint32_t carry = (a & b)<<1; //cary is produced only when a and b are 1, carry is passed to left side, thus leftshift it
		a = a ^ b; // XOR performs addition without carry 0^0=0,0^1=1,1^0=1,1^1=0
		b = carry;
	}
	return a;
}

/* This function is to multiple by 7 using shift operation */
uint32_t mullby7(uint32_t reg){
	reg = (reg << 3); // left shift by 3 means multiplying by 8 (2^3)
	reg = reg -1; //gives 7reg = 8reg - reg
	return reg;
}

/* This function is to multiply by 9 using shift operation */
uint32_t mullby9(uint32_t reg){
	return reg = (reg << 3)+reg;
}

/* This function is to check if two intergers have opposite sign */
int checksign(int a, int b){
	int sign = (a^b); //This MSB bit will have 0 & 1 if different signs, 
					   //The a xor b becomes 1 only if MSB bits are 0 and 1 (means a and b have different sign)
   return (sign<0);
}

/* This function is to rounding up a number to it's next 2 power(Ring buffer sizing) */
uint32_t roundup2power(uint32_t x){
	if(x==0) return 1;
	x--;
	x |= x >> 1;
	x |= x >> 2;
	x |= x >> 4;
	x |= x >> 8;
	x |= x >> 16;
	return x+1;
}

/* This function is to find first set and last set bit position in a reg */
int findfirstset(uint32_t reg){
	if(reg==0) return 0;
	int pos=0;
	while((reg & 1U)==0){ //the loop will continue till the fist bit appears
		reg = reg >> 1;
		pos++;
	}
	return pos;
}

int findlastset(uint32_t reg){
	int pos=0;
	while(reg){ //the loop will be breaked on arriaval of 0 after last set bit
		reg = reg>>1;
		pos++;
	}
	return pos;
}
	
