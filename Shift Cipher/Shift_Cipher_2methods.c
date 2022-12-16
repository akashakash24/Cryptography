/* 

Name : Akash B
Roll No : CS22M504
Subject : Cryptography
Assignment Number : 1
Question : 1.2
Topic : Shift / Ceaser Cipher

1.2. We received the following ciphertext which was encoded with a shift cipher:
xultpaajcxitltlxaarpjhtiwtgxktghidhipxciwtvgtpilpit
ghlxiwiwtxgqadds.

1. Perform an attack against the cipher based on a letter frequency count: How
many letters do you have to identify through a frequency count to recover the
key? What is the cleartext?

2. Who wrote this message?


Approach :

There are 2 methods 

1) Absolute difference method
2) coincident index method

*/

#include<stdio.h>
#include<string.h>


/* Finding Alpha and Beta

Alpha is summation Pi squared = Sum of square of probabilities of alphabets 

Beta is Summation pi,qi+j (rotation)

*/

float fn_get_alpha_probability() {
        float ch[] = {0.082, 0.015, 0.028, 0.043, 0.127, 0.022, 0.020, 0.061, 0.070, 0.002, 0.008, 0.040, 0.024, 0.067, 0.075, 0.019, 0.001, 0.060,
                      0.063, 0.091, 0.028, 0.010, 0.023, 0.001, 0.020, 0.001};
        float beta = 0;
        int i = 0;
        for(i = 0; i < sizeof(ch)/sizeof(ch[0]); i++) {
                beta += ch[i]*ch[i];
        }
        return beta;
}
// Finding absolute difference - by subtraction
float find_delta(float *prob_dist) {
        float ch[] = {0.082, 0.015, 0.028, 0.043, 0.127, 0.022, 0.020, 0.061, 0.070, 0.002, 0.008, 0.040, 0.024, 0.067, 0.075, 0.019, 0.001, 0.060,
                      0.063, 0.091, 0.028, 0.010, 0.023, 0.001, 0.020, 0.001};
        float delta = 0;
        int i= 0;
        for(i = 0; i < 26; i++) {
                if(prob_dist[i] > ch[i]) {
                        delta += (prob_dist[i] - ch[i]);
                }
                else {
                        delta += (ch[i] - prob_dist[i]);
                }
        }
        return delta;
}
// Find Beta
float fn_find_beta_value(float *prob_dist) {
        float ch[] = {0.082, 0.015, 0.028, 0.043, 0.127, 0.022, 0.020, 0.061, 0.070, 0.002, 0.008, 0.040, 0.024, 0.067, 0.075, 0.019, 0.001, 0.060,
                      0.063, 0.091, 0.028, 0.010, 0.023, 0.001, 0.020, 0.001};
        float beta = 0;
        int i= 0;
        for(i = 0; i < 26; i++) {
                beta += ch[i]*prob_dist[i];
        }
        return beta;
}
// Generate shifted ciphertext
void fn_shift_ciphertext(char *msg, char *ciphertext, int shift_len){
        int i;

        if (shift_len > 25)
                shift_len = shift_len%25;

        for(i = 0; msg[i]; i++) {
                ciphertext[i] = (msg[i] - 'a' + shift_len) % 26 + 'a';
        }
        ciphertext[i] = '\0';

}
// Find Probability distribution
void fn_find_prob_distribution(char *msg, float *prob_dist) {
        int i;
        int msg_len = 0;
        int character_frequency[26] = {0};
        msg_len = strlen(msg);
        for(i = 0; msg[i]; i++) {
                character_frequency[msg[i] - 'a']++;
        }
        for(i = 0; i < 26; i++) {
                prob_dist[i] = (float)character_frequency[i]/msg_len;
        }
}

// For co incidence index metod, find meta closest to alpha
int fn_find_beta_value_close_to_alpha(float *beta, int *index_closest_beta) {
        float alpha = fn_get_alpha_probability();
        float min_diff = alpha;
        int beta_idx = 0;
        int i = 0;
        for(i = 0; i < 26; i++) {
                if(beta[i] > alpha) {
                        if ((beta[i] - alpha) < min_diff) {
                                beta_idx  = i;
                                min_diff = beta[i] - alpha;
                        }
                }
                else {
                        if ((alpha - beta[i]) < min_diff) {
                                beta_idx = i;
                                min_diff = alpha - beta[i];
                        }
                }
        }
        *index_closest_beta = beta_idx;
}


/*
----------------------------------------------------------------------------------------------------
Driver function - Main Function
----------------------------------------------------------------------------------------------------
*/


int main() {
        char ciphertext[100] = "rkkrtb";
        int character_frequency[26] = {0};
        int c_len = 0,i=0,min_delta_shift=0;
        char msg_txt[100] = {0} , dummy_temp[100] = {0};
        float tmp_prob_dist[26] = {0};
        float delta = 0,beta=0,min_delta = 200; // A high value used for initial comparison
        float beta_list[26];
        int index_closest_beta = 0 ;
        c_len = strlen(ciphertext);
        
        printf("Total Number of characters in given ciphertext : %d\n", c_len);

        /* Absolute difference method */
        /*delta = modulus of (p-q) */
        // This method uses the delta between probability distributions of english alphabet text (we already know) and cipher text (that we calculated). At Whichever shift we get the minimum delta, that is the key
        for (i = 0; i < 26; i++) {
                memset(dummy_temp, 0, sizeof(dummy_temp));
                memset(tmp_prob_dist, 0, sizeof(tmp_prob_dist));
                // Shift the ciphertext by index 
                fn_shift_ciphertext(ciphertext, dummy_temp, i);
                // Find Probability Distribution 
                fn_find_prob_distribution(dummy_temp, tmp_prob_dist);
                // Find delta (Absolute difference)
                delta = find_delta(tmp_prob_dist);
                
                printf(" @ %d , Message is %s , Delta is %f \n",i,dummy_temp,delta);
                
                if(delta < min_delta) {
                        min_delta = delta;
                        min_delta_shift = i;
                }
        }
        printf("Min delta : %f\n", min_delta);
        printf("Min delta shift : %d\n", min_delta_shift);
        printf("The Message is shifted by %d\n", 26 - min_delta_shift);
        
        int var,temp_var2 = 0;
        int var1;


		printf("\n Decrypted Plain text using Absolute Difference method \n");
		printf("--------------------------------------------------------\n");	
		
       	for (i =0; i< strlen(ciphertext);i++)
        {
			var1 = (ciphertext[i])- 97;
			
			temp_var2 = ((var1-(26-min_delta_shift)))%26;
			
			if (temp_var2<0)
				temp_var2 += 26;
				
            printf("%c",temp_var2+97);
            

        }
		        
        printf("\n--------------------------------------------------------\n");
        
        
       /*coincident index method */
       /*
       	This method uses 2 denotions - Alpha and Beta
		Alpha is sum of square of English alphabet probabilities
		Beta for each j is sum of all Plain text prob * Shifted text proj
		Whichever Beta is closer to alpha, that index is the key

       */
        for (i = 0; i < 26; i++) {
                memset(dummy_temp, 0, sizeof(dummy_temp));
                memset(tmp_prob_dist, 0, sizeof(tmp_prob_dist));
                // Shift the ciphertext by index 
                fn_shift_ciphertext(ciphertext, dummy_temp, i);
                // Find Probability Distribution 
                fn_find_prob_distribution(dummy_temp, tmp_prob_dist);
                // Find Beta
                beta = fn_find_beta_value(tmp_prob_dist);
                printf(" @ %d , Message is %s , Beta is %f \n",i,dummy_temp,beta);
                beta_list[i] = beta;
        }
        
        
        // Find Closest Beta Value
        fn_find_beta_value_close_to_alpha(beta_list, &index_closest_beta);
        // Find Alpha
        printf("Alpha : %f\n", fn_get_alpha_probability());
        // Find Beta, closest to alpha
        printf("Beta closest to alpha : %f\n", beta_list[index_closest_beta]);
        // Find Closest Beta Index
        printf("Closest beta index : %d\n", index_closest_beta);
        printf("Msg text is shifted by %d\n", 26 - index_closest_beta);
        
        printf("\n Decrypted Plain text using Coincidence Index method \n");
		printf("--------------------------------------------------------\n");	
		
       	for (i =0; i< strlen(ciphertext);i++)
        {
			var1 = (ciphertext[i])- 97;
			
			temp_var2 = ((var1-(26-min_delta_shift)))%26;
			
			if (temp_var2<0)
				temp_var2 += 26;
				
            printf("%c",temp_var2+97);
            

        }
		        
        printf("\n--------------------------------------------------------\n");
        
        
}

