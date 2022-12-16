#include<stdio.h>
#include<stdint.h>
#include<string.h>
#include<stdlib.h>
#include <time.h>
#include<math.h>
#define MESSAGE_SIZE 100
#define PADDED_MESSAGE_SIZE MESSAGE_SIZE + 100

/* 

Feistel Cipher 

General Description : 

1) Get a plain text string input
2) Convert to 8 bit binary format and apply padding
3) Divide the plain text into 2 halves, Left and Right
4) Generate random keys and then perform exor

First round :

f1= xor(R1, K1)
R2= xor(f1, L1)
L2=R1

similarly next rounds

Code Description :

The main intention of this exercise is to see how a change in single bit or character changes the cipher text. 
This is done by calculating hamming distance between them.

Things to note in the code:

1) The code uses 2 messages - msg1 and msg2 , where msg2 will have a one character change, from which we can wee hamming distance between msg1 and msg2 - HD(u,v)
2) The inputs  which are not multiples, are poadded with *
3) The key generation is done using random generation
4) In each block we 16 rounds of computation and the code compares u & v to get Hamming distance
5) The most important thing to consider is the fn_proper_function. Just using Exor will give less hamming distance. The fn_proper_function should be used in such a way that each si should depend on all text charcters to get more hamming distance
6) Also strings should be unsigned charcters , as by default signed char ranges from -128 to 127 and if exceeds, then si becomes -ve , thereby being inefficient
7) Hamming distance is found by exor and then calculating set bits

*/

// function to add padding to given message text
void fn_pad_msg_txt(unsigned char *message, unsigned char *padded_message,
                 int *padded_message_length) {
        int len,i ;
        int padded_char_count = 0; // Number of characters to be padded
        len = strlen(message);
        if(len <= 8) {
                padded_char_count = 8 - len;
        }
        else {
                padded_char_count = 8 - ((len) % 8);
        }
        printf("Message Length : %d \n Padding Length : %d\n", len, padded_char_count);
        
        // If we dont pad any character (given message text is already in multiples of bits) , then copy the string else add any pad character
        if(!padded_char_count) {
                strncpy(padded_message, message, MESSAGE_SIZE-1);
                *padded_message_length = len;
        } else {
                strcpy(padded_message, message);
                for(i = len; i <= (len + padded_char_count); i++) {
                        padded_message[i] = '*'; // padding using any character, here using *
                }
                *padded_message_length = len + padded_char_count;
        }
        printf("Padded Message Length : %d\n", *padded_message_length);
}

// function to Print Padded Text
void fn_print_padded_txt(unsigned char *txt, int padded_message_length) {
        int i = 0,j=0;
        int num_blocks;
        printf("Text in blocks - ");
        num_blocks = padded_message_length/8;
        printf("Number of Blocks : %d\n", num_blocks);
        for(i = 0, j = 0; i < num_blocks; i++) {
                printf("Block %d : [", i);
                for(j = i*8; j < i*8 + 8; j++) {
                        if(txt[j] == '\0') {
                                printf("0 ");
                        } else {
                                printf("%x ",  (unsigned char)txt[j]);
                        }
                }
                printf("]\n");
        }
}
// Random key generation 
int fn_generate_key(unsigned char (*key)[4]) {
        unsigned char buffer[5]= {0};
        int i;
        //The C library fn_proper_function void srand(unsigned int seed) seeds the random number generator used by the fn_proper_function rand.
        srand(time(0));
        for(i = 0; i < 16; i++) {
                snprintf(buffer, 5, "%d", 1000+(rand()%9000));
                strncpy(key[i], buffer, 4);
        }
}

// function to Print key 

void fn_print_key_value(unsigned char (*key)[4]) {
        int i = 0;
        for(i = 0; i < 16; i++) {
                printf(" k%d : ", i);
                printf("%c%c%c%c",key[i][0], key[i][1], key[i][2], key[i][3]);
                printf("\n");
        }
}

// L2=R1 and so on 

int fn_create_new_left_i_right_i(unsigned char *txt, unsigned char *mi) {

        txt[0] = txt[4];
        txt[1] = txt[5];
        txt[2] = txt[6];
        txt[3] = txt[7];
        
        txt[4] = mi[0];
        txt[5] = mi[1];
        txt[6] = mi[2];
        txt[7] = mi[3];
}
// does exor and stores 
int fn_compute_fn_proper_function(unsigned char *txt, unsigned char *si, unsigned char *mi) {
        mi[0] = txt[0] ^ si[0];
        mi[1] = txt[1] ^ si[1];
        mi[2] = txt[2] ^ si[2];
        mi[3] = txt[3] ^ si[3];
}

// swap characters

int swap(unsigned char *a, unsigned char *b) {
		//Swap using bitwise XOR, sequence point introduced using comma
        (*a ^= *b), (*b ^= *a), (*a ^= *b);
}

//The fn_proper_function should be used in such a way that each si should depend on all text charcters to get more hamming distance f(R,k)
// we should make F(R,k) in such a way that a small change in R results in a big change in the output of F(R,K).
/*
int fn_proper_func(unsigned char *txt, unsigned char *key, unsigned char *si) {
        si[0] = (key[0] ^ txt[0] ^ txt[1] ^ txt[2] ^ txt[3])%256; // %256 to get 1 byte value, as it is unsigned
        si[1] = (key[1] ^ txt[0] ^ txt[1] ^ txt[2] ^ txt[3])%256;
        si[2] = (key[2] ^ txt[0] ^ txt[1] ^ txt[2] ^ txt[3])%256;
        si[3] = (key[3] ^ txt[0] ^ txt[1] ^ txt[2] ^ txt[3])%256;
}
*/

int fn_proper_func(unsigned char *txt, unsigned char *key, unsigned char *si) {
        si[0] = (key[0] ^ txt[0] * txt[1] * txt[2] * txt[3])%256; // %256 to get 1 byte value, as it is unsigned
        si[1] = (key[1] ^ txt[0] * txt[1] * txt[2] * txt[3])%256;
        si[2] = (key[2] ^ txt[0] * txt[1] * txt[2] * txt[3])%256;
        si[3] = (key[3] ^ txt[0] * txt[1] * txt[2] * txt[3])%256;
}


// feistel cipher algorithm
int fn_feistel_cipher_algo(unsigned char *txt, unsigned char (*key)[4], int fn_decrypt,
                 unsigned char (*midway_values_tempmsg)[16][8]) {
        unsigned char si[4];
        unsigned char mi[4];
        unsigned char (*temp_key);
        int i;
		// 16 rounds of encryption
        for(i = 0; i < 16; i++) {
                if(fn_decrypt)
                        temp_key = key[15-i];
                else
                        temp_key = key[i];
				// exor and store
                fn_proper_func(txt+4, temp_key, si);
                // proper function - complexier the function - better the encryption will be 
                fn_compute_fn_proper_function(txt, si, mi);
                // once computed, need to create new Left and Right
                fn_create_new_left_i_right_i(txt, mi);
                if(fn_decrypt  == 0) {
                        strncpy(midway_values_tempmsg[0][i], txt, 8);
                }
        }
		
		// block swap at the end of 16 rounds
        swap(txt, txt+4);
        swap(txt+1, txt+5);
        swap(txt+2, txt+6);
        swap(txt+3, txt+7);
}

// Encryption function  - encrypt-each block - separate feistel algo

int fn_encrypt(unsigned char * padded_message, int padded_message_length, unsigned char (*key)[4],
            unsigned char (*midway_values_tempmsg)[16][8]) {
        int num_blocks_in_msg_txt;
        int i;

        num_blocks_in_msg_txt = padded_message_length/8;
        for(i = 0; i < num_blocks_in_msg_txt; i++) {
                fn_feistel_cipher_algo(padded_message + i*8, key, 0, midway_values_tempmsg + i);
        }

}

// Decryption Function - decrypt each block 

int fn_decrypt(unsigned char * txt, int txt_length, unsigned char (*key)[4]) {
        int num_blocks_in_txt;
        int i;
        num_blocks_in_txt = txt_length/8;
        for(i = 0; i < num_blocks_in_txt; i++) {
                fn_feistel_cipher_algo(txt + i*8, key, 1, NULL);
        }
}

// Using intermediate results to calculate hamming distance
int fn_print_intermediate_results(int num_blocks_in_msg_txt,
                               unsigned char (*midway_values_tempmsg)[16][8]) {
        int i, j , k;
        for(i = 0; i < num_blocks_in_msg_txt; i++) {
                for(j = 0; j < 16; j++) {
                        for(k = 0; k < 8; k++) {
                                printf("%x", midway_values_tempmsg[i][j][k]);
                        }
                        printf("\n");
                }
        }
}

// Hamming distance - find exor and count number of set bits
int fn_hamming_distance(unsigned char a[8], unsigned char b[8]) {
        unsigned char c;
        int no_of_set_bits = 0;
        int i;
        for(i = 0; i < 8; i++) {
                c = a[i]^b[i];
                while (c) {
                        c = c & (c-1);
                        no_of_set_bits++;
                }
        }
        return no_of_set_bits;
}
// compare u and v 
int fn_cmp_u_and_v(unsigned char (*midway_values_tempmsg1)[16][8],
                    unsigned char (*midway_values_tempmsg2)[16][8],
                    int num_blocks_in_msg_txt) {
        int i, j , k, x;
        printf("U and V (msg1 and msg2) :\n");
        for(i = 0; i < num_blocks_in_msg_txt; i++) {
                printf("Block : %d Comparison of U & V \n", i);
                for(j = 0; j < 16; j++) {
                        printf("u%d ", j+1);
                        for(k = 0; k < 8; k++) {
                                printf("%02x", midway_values_tempmsg1[i][j][k]);
                        }
                        printf(" ");
                        printf("v%d ", j+1);
                        for(k = 0; k < 8; k++) {
                                printf("%02x", midway_values_tempmsg2[i][j][k]);
                        }
                        x = fn_hamming_distance(midway_values_tempmsg1[i][j], midway_values_tempmsg2[i][j]);
                        printf(" hd : %d", x);
                        printf("\n");
                }
        }
}
// Decrypted message 
int print_fn_decrypted_msg_txt(unsigned char *txt, int len) {
        int i;
        for(i = 0; i < len; i++) {
                if(txt[i] ==  '*')
                        break;
                printf("%c", txt[i]);
        }
        printf("\n");
}

int main()
{
		// we have 2 messages - msg1 and msg 2 for which we have to change a bit and calculate hamming distance
		
        unsigned char msg1[MESSAGE_SIZE];// = "feistel cipher assignment by akash";
        printf("Enter Plain Text Message 1:\n");
        fgets(msg1, MESSAGE_SIZE, stdin);
        unsigned char padded_message_1[PADDED_MESSAGE_SIZE] = {0};
        
        unsigned char msg2[MESSAGE_SIZE];// = "Feistel cipher assignment by akash";
        printf("Enter Plain Text Message 2:\n");
        fgets(msg2, MESSAGE_SIZE, stdin);
        unsigned char padded_message_2[PADDED_MESSAGE_SIZE] = {0};
        int len = 0;
        int i , j, k;
        int num_blocks_in_msg_txt = 0;
        int padded_message_length = 0;
        unsigned char key[16][4] = {0};
        unsigned char (*midway_values_tempmsg1)[16][8];
        unsigned char (*midway_values_tempmsg2)[16][8];

        len = strlen(msg1);
        if (len + 64 >= PADDED_MESSAGE_SIZE) {
                printf("Msg len is too long\n");
                return -1;
        }

        printf("Plain Message txt 1 : %s\n", msg1);
        printf("Plain Message txt 2 : %s\n", msg2);
        fn_pad_msg_txt(msg1, padded_message_1, &padded_message_length);
        fn_print_padded_txt(padded_message_1, padded_message_length);

        fn_pad_msg_txt(msg2, padded_message_2, &padded_message_length);
        fn_print_padded_txt(padded_message_2, padded_message_length);

        printf("Length of Original Plain Text : %d\n", len);
        printf("Length of Padded Message : %d\n", padded_message_length);
        printf("No of 64 bit blocks in padded msg txt : %d\n", padded_message_length/8);

        fn_generate_key(key);
        fn_print_key_value(key);

        num_blocks_in_msg_txt = padded_message_length/8;
        midway_values_tempmsg1 = malloc(sizeof(*midway_values_tempmsg1) * num_blocks_in_msg_txt);
        fn_encrypt(padded_message_1, padded_message_length, key, midway_values_tempmsg1);

        midway_values_tempmsg2 = malloc(sizeof(*midway_values_tempmsg2) * num_blocks_in_msg_txt);
        fn_encrypt(padded_message_2, padded_message_length, key, midway_values_tempmsg2);

      	printf("Encrypted Message 1  : \n");
		fn_print_padded_txt(padded_message_1, padded_message_length);

		// Print Intermediate results
		fn_print_intermediate_results(num_blocks_in_msg_txt, midway_values_tempmsg1);
		fn_print_intermediate_results(num_blocks_in_msg_txt, midway_values_tempmsg2);

        fn_cmp_u_and_v(midway_values_tempmsg1, midway_values_tempmsg2, num_blocks_in_msg_txt);

        fn_decrypt(padded_message_1, padded_message_length, key);
        fn_decrypt(padded_message_2, padded_message_length, key);
        printf("Decrypted Message 1 in blocks : \n");
        fn_print_padded_txt(padded_message_1, padded_message_length);
        printf("Decrypted Message 2 in blocks : \n");
        fn_print_padded_txt(padded_message_2, padded_message_length);
        printf("Decrypted Text 1 : ");
        print_fn_decrypted_msg_txt(padded_message_1, padded_message_length);
        printf("Decrypted Text 2 : ");
        print_fn_decrypted_msg_txt(padded_message_2, padded_message_length);
}


