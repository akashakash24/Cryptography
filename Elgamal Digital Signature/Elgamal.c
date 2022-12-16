#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>
#include<stdint.h>

int64_t  pf[10000],j_1=0;

// Function to Find Prime Factor
void prime_factor(int64_t  n)
{
	int flag = 0;
	int i=0;
	while(n%2 == 0)
	{
		flag=1;
		n=n/2;
	}
	if(flag)
		pf[i++]=2;

	flag = 0;
	for(int64_t  j=3; j*j<=n ;j+=2)
	{
	
		while(n%j==0){
		flag = 1;
		n=n/j;
		}

		if(flag==1){
			pf[i++]=j;
		}
	
	}
	//to handle corner case ex:3
	if (n>2){
			pf[i++]=n;
	}
			j_1=i;
	for(int64_t  k=0;k<j_1;k++)
		printf("Prime Factors %d\n",pf[k]);
}

// Function to Find Mod Inverse. Using repetitive Mod to handle Large Numbers
int64_t  modInverse(int64_t  a, int64_t  m)
{
    for (unsigned long long  int x = 1; x < m; x++)
    {
        if (((a%m) * (x%m)) % m == 1)
        {
            return x;
        }
    }
}

// Function to Find Mod Power. Similar To x ^ y mod q format
int64_t  mod_power(int64_t  d, int64_t  e, int64_t  p)
{
    int64_t  res=1;
    while(e>0) {
        if(e%2==1) {
            res=(res*d)%p;
        }
        d=(d*d)%p;
        e=e/2;
    }
    return res;
} 


// Function to check if a number is primitive root or not
void Is_Primitive(int64_t  alpha, int64_t  q)
{

	long int array_val[q-1];
	int j=0;
	for (int64_t  i =1;i<q;i++,j++)
	{
		array_val[j] = mod_power(alpha,i,q);
	}
	
	for(int i=0; i<q; i++)
	{	
    	for(int j=i+1;j<q-2;j++)
    	{
			
    		if(array_val[i]==array_val[j])
    		{
				printf("Alpha is Not a Primitive Root of q \n");
				exit(0);
   			}	
   		}
	}
}


// Calculate modulus of a large number
int64_t  mod_calc(int64_t  a, int64_t  b)
{
   if(b < 0) //you can check for b == 0 separately and do what you want
     return -mod_calc(-a, -b);   
   int ret = a % b;
   if(ret < 0)
     ret+=b;
    
   return ret;
}

// Check if a number is prime or not
int IsPrime(int64_t  n)
{
    int flag =1;
    // Iterate from 2 to sqrt(n)
    for (int64_t  i = 2; i <= sqrt(n); i++)
    {
 
        // If n is divisible by any number between
        // 2 and n/2, it is not prime
        if (n % i == 0) {
            flag = 0;
            break;
        }
    }
    return flag;
}


// Function to find the GCD of 2 numbers
int64_t  GCD(int64_t  n1, int64_t  n2)
{
	
    n1 = ( n1 > 0) ? n1 : -n1;
    n2 = ( n2 > 0) ? n2 : -n2;
//	printf("\n n1 = %d",n1);
//	printf("\n n2 = %d",n2);
    while(n1!=n2)
    {
        if(n1 > n2)
            n1 -= n2;
        else
            n2 -= n1;
    }
    return n1;
}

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

/*
string EEA(string p, string q)
{
	string qu,a,b,r,t1,t2,t;
	string tp;
		a=q;
		b=p;
		t1="0";
		t2="1";
		//cout << "\n b " <<b;
		//cout << "\n cmp " <<string_compare(b,"0");
while (string_compare(b,"0")!=0)
{

	qu=division(a,b);
	r=modulo(a,b);
//	string str1=t2;
//	string str2=q;
//	int flag=0;
//	if((str1.at(0) == '-' || str2.at(0) == '-') &&
//        (str1.at(0) != '-' || str2.at(0) != '-' ))
//        flag = 9;
// 
// 
//    if(str1.at(0) == '-')
//        str1 = str1.substr(1);
//   
//    if(str2.at(0) == '-')
//        str2 = str2.substr(1);
//	tp=multiplication(str1,str2);
//	if (flag ==9) {
//		tp="-"+t2;
//	}
//	if (string_compare(t1,tp) == -1)
//	{
//		// means t2*qu > t1 , do addition
//		cout << "\n T1 < T2 Q";
//		t=addition(t1,tp);
//		t="-"+t;
//	}
//	else
//	{
//		cout << "\n T1 >= T2 Q";
//		t=subtraction(t1,tp);
//	}
	t=subtraction(t1,multiplication(t2,qu));
	cout << "\n qu " <<qu;
	cout << "\n a " <<a;
	cout << "\n b " <<b;
	cout << "\n r " <<r;
	cout << "\n t1 " <<t1;
	cout << "\n t2 " <<t2;
	cout << "\n t2 q " << tp;
	cout << "\n t " <<t;
	a=b;
	b=r;
	t1=t2;
	t2=t;

	
}
return t1;
}
*/

// Function to generate Random number which is relatively co prime with the prime Number

int64_t  randomNumber(int64_t  q)
{
    int64_t  randNo =  rand()%q;
    int64_t  ans;
    for (int64_t  i =randNo;i>0; i--)
    	{
    		if (GCD(q-1,i) == 1)
    		{
			
    			ans=i;
    			break;
    	}
		}
    return ans%q;
    
}

// Smallest Primitive Element

int64_t  Smallest_prim(int64_t  n){
   int64_t  phi = n-1;
   prime_factor(phi);

   for (int64_t  r=2; r<=phi; r++){
      int flag = 0;
      for (int64_t  i = 0; i < j_1; i++){
         if (mod_power(r, phi/pf[i], n) == 1){
            flag = 1;
            break;
         }
      }
      if (flag == 0)
	printf("Smallest Primitive Root is %d\n",r);
         return r;
      } 

   return -1;
}

// Using Robert Sedgewick's algorithm for hashing
int64_t  GenerateHash(char* str, int64_t  len)
{
   int64_t  result = 0;
   int64_t  b    = 378551;
   int64_t  a    = 63689;
   int64_t  i    = 0;

   for(i=0; i<len; str++, i++)
   {
      result = result*a + (*str);
      a = a*b;
   }

   return result;
}

// Driver code
int main() 
{
    int64_t  q,alpha,m,k,xa,ya,s1,s2;
    int c;
    // 19 , 10 

    printf("\n Enter Prime Number q = ");
    scanf("%jd",&q);
    
    if(!IsPrime(q))
    {
        printf("\n Q should be prime number. Given %jd. Exiting....", q);
        exit(0);
    }
    
    printf("\n Do You want to enter Alpha manually or use the minimum primitive root? \n Enter 1 if Manually you want to enter alpha else type any other number : ");
    scanf("%d",&c);

    switch(c)
    {
    	case 1:
    		{
    		printf("\n Enter Alpha = ");
    		scanf("%jd",&alpha);
    		Is_Primitive(alpha,q);
    		break;
    		}
    	default :
    		{
    		alpha = Smallest_prim(q);
    		printf("\n Value of Alpha chosen is %jd ",alpha);

    		}
	}
       	
	// generate xa - xa lies between 1 and q-1
	xa=rand() % q;
	printf("\n Value of Xa = %jd",xa);
	ya=mod_power(alpha,xa,q);  // ya = alpha power xa mod q
	printf("\n Value of Ya = %jd",ya);
	printf("\n Private Key = %jd",xa);
	printf("\n Public Key = {%jd,%jd,%jd}",q,alpha,ya);
	
	/* 
	
	m= H(M) and 0<=m<=q-1
	
	There are 2 ways of generating m - Either directly generate a random number between 0 to q-1 for m or use any hash functions and run it over M
	
	*/
	
	int choice;
	char * msg;
	
	printf("\n There are 2 ways of generating m - Either directly generate a random number between 0 to q-1 for m or use any hash functions and run it over M. ");
	printf("\n Enter 1 for entering message and using Hash Function else press any ");
	scanf("%d",&choice);
	switch (choice)
	{
		case 1:
			
			msg = malloc(256);
			printf("\n 1 is Pressed. Enter a message : ");
			scanf("%255s", msg); // Don't read more than 255 chars
			m = GenerateHash(msg,strlen(msg));
			printf("\n Hash Is generated. Hashed value is %jd",m);
			m=m % q;
			printf("\n Modified hash value after rounding off to fit the range is %jd",m);
			break;
		default:
			m=rand() % q;
			printf("\n m value is %jd",m);
			
			
	}
	
	k=randomNumber(q); //Generate k , and check gcd(k,q-1)=1
	printf("\n k is %jd",k);
	s1 = mod_power(alpha,k,q); // s1= alpha power k mod q
	
	printf("\n ************************************** ELGAMAL DIGITAL SIGNATURE **************************************");
	
	printf("\n Value of S1 = %jd",s1);
	int64_t  KInv = modInverse(k, q-1);
	printf("\n Value of KInv = %jd",KInv);
	//s2= kinv (m-XAS1) mod q-1
	int64_t  temp = KInv*(m-(xa*s1));
	printf("\n Value of m-xa*s1 = %jd",m-(xa*s1));
	s2=mod_calc(temp,q-1);
	printf("\n Value of KInv*(m-xa*s1); = %jd",temp);
	printf("\n Value of S2 = %jd",s2);
	printf("\n Signature Pair (S1,S2) = (%jd , %jd)",s1,s2);
	
	printf("\n ********************************************************************************************************");
    
    
    printf("\n ********************************************* VERIFICATION *********************************************");

	int64_t  v1,v2;
	//v1= alpha power m mod q
	v1=mod_power(alpha,m,q);
	printf("\n Value of v1 = %jd",v1);
	v2 = shamirsTrick(ya,s1,s1,s2,q);
	printf("\n Value of v2 = %jd",v2);
	if (v1 == v2)
	{
		printf("\n V1 = V2 . Therefore Signature is Valid");
	}
	else
	{
		printf("\n V1 != V2 . Therefore Signature is Not Valid");
	}
	
    printf("\n ********************************************************************************************************\n");
    return 0;
}
