#include <iostream>
#include <sstream>
#include "md5.h"
#include <string>
#include <bitset>
using namespace std;
using std::string;
using std::cout;
using std::endl;
#include <bits/stdc++.h> 
#define BLOCK_SIZE 512 // 512 bits
#define BLOCK_SIZE_BYTE BLOCK_SIZE/8
// In-place rotates s towards left by d
void leftrotate(string &s, int d)
{
    reverse(s.begin(), s.begin()+d);
    reverse(s.begin()+d, s.end());
    reverse(s.begin(), s.end());
}
 
// In-place rotates s towards right by d
void rightrotate(string &s, int d)
{
   leftrotate(s, s.length()-d);
}

// Binary to Decimal conversion
int binaryToDecimal(string n)
{
    string num = n;
    int dec_value = 0;


    int base = 1;

    int len = num.length();
    for (int i = len - 1; i >= 0; i--) {
        if (num[i] == '1')
            dec_value += base;
        base = base * 2;
    }

    return dec_value;
}

// Binary to string conversion
string convertstringfrombinary(string binarystr)
{
    string temp4 = "";
    string plainencrytext = "";
    int count = 0;

    int length = binarystr.length();
    int size = length%8;
    reverse(binarystr.begin(),binarystr.end());
    if(size!=0)
    {

    binarystr = binarystr.append(8-size,'0');
    }
    reverse(binarystr.begin(),binarystr.end());


    for(int i = 0; i<binarystr.length();i++)
    {

        if (count < 8)
        {

        temp4 = temp4 + binarystr[i];
        count++;

        }

        if (count >= 8)
        {
        int val = binaryToDecimal(temp4);



        plainencrytext = plainencrytext + char(val);

        temp4 = "";
        count = 0;
        }
    }
    return plainencrytext;
}
// Exor two binary strings
string xoring(string a, string b, int n){
string ans = "";
     
    // Loop to iterate over the
    // Binary Strings
    for (int i = 0; i < n; i++)
    {
        // If the Character matches
        if (a[i] == b[i])
            ans += "0";
        else
            ans += "1";
    }
    return ans;
}

long long int findRandom()
{
    // Generate the random number
    long long int num = ((long long int)rand() % 2);
 
    // Return the generated number
    return num;
}
//  generateBinaryString 
string generateBinaryString(long long int N)
{
    srand(time(NULL));
 
    // Stores the empty string
    string S = "";
 
    // Iterate over the range [0, N - 1]
    for (long long int i = 0; i < N; i++) {
 
        // Store the random number
        long long int x = findRandom();
 
        // Append it to the string
        S += to_string(x);
    }
 
    // Print the resulting string
    return S;
}
// Convert hexadecimal to Binary
string hextobin(const string &s){
    string out;
    for(auto i: s){
        uint8_t n;
        if(i <= '9' and i >= '0')
            n = i - '0';
        else
            n = 10 + i - 'A';
        for(int8_t j = 3; j >= 0; --j)
            out.push_back((n & (1<<j))? '1':'0');
    }

    return out;
}
// Convert Binary to hexdecimal
string bintohex(const string &s){
    string out;
    for(int i = 0; i < s.size(); i += 4){
        int8_t n = 0;
        for(int j = i; j < i + 4; ++j){
            n <<= 1;
            if(s[j] == '1')
                n |= 1;
        }

        if(n<=9)
            out.push_back('0' + n);
        else
            out.push_back('A' + n - 10);
    }
	return out;
}


// Convert string to binary
string toBinary(string str) {
	string binary;
	for (size_t i = 0; i < str.size(); i++)
	{
		binary += bitset<8>(str.c_str()[i]).to_string();
	}
	return binary;
}
// Generate random string of characters
string generatekeystring(int max_length , int p){
    string possible_characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
	leftrotate(possible_characters,p);
    random_device rd;
    mt19937 engine(rd());
	std::shuffle(possible_characters.begin(), possible_characters.end(), engine);
    uniform_int_distribution<> dist(0, possible_characters.size()-1);
    string ret = "";
    for(int i = 0; i < max_length; i++){
        int random_index = dist(engine); //get index between 0 and possible_characters.size()-1
        ret += possible_characters[random_index];
    }
    return ret;
}

string repeat(string s, int n)
{
    // Copying given string to temporary string.
    string s1 = s;
 
    for (int i=1; i<n;i++)
        s += s1; // Concatenating strings
 
    return s;
}
// Check if a string is a binary string
bool IsBinaryString (string s)
{
	bool flag = true;
	for (std::string::size_type i = 0; i < s.size(); i++) {
        if ((s[i] == '0') || (s[i] == '1'))
		{
			flag = true;
		}
		else
		{
			flag = false;
			break;
		}
    }
	return flag;
}

// Driver Code
int main(int argc, char *argv[])
{
 
	string message;
	//string message = "11000010110000101100001";
	//cout << "\n message to bi "<<convertstringfrombinary("1100000110000101100001");
	//cout << "\n message to bi "<<convertstringfrombinary("11000011100001");
	cout << "\n Enter Plain Text or Bit Stream : ";
	//cin >> message;
	getline(cin, message);
	long int pad_len;
	string kk;
	cout << "\n Message Length is " << message.length();
	//cout << "\n Message Bit size total is " << message.length()*8;
	//cout << "\n Message to Binary :" << toBinary(message);
	int llp;
	string main_msg;
	// add 0 pad to front if binary string and doesn't match character length
	if (IsBinaryString(message))
	{
		
		cout << "\n Input is a binary string : "<< message;
		if (message.length()%8 !=0)
		{
		llp = 8- (message.length()%8);
		cout << "\n Pad to be added " << llp;
		kk=repeat("0",llp);
		//message=strcat(kk,message);
		message=kk.append(message);
		cout << "\n Message after padding " << message;
		}
		main_msg = convertstringfrombinary(message);
		cout << "\n Converted string from binary after pad" << main_msg;
		cout << "\n Converted string length" << main_msg.length();
		
	}
	else
	{
		
		main_msg = message;
		cout <<"\n Message in binary : "<<toBinary(message);
	}
	
	cout << "\nFinal Main Message :" << main_msg;
	string key;
	string binary_key;
	// Generate Key string
	key = generatekeystring(BLOCK_SIZE_BYTE,main_msg.length());
	//key = rand_str(BLOCK_SIZE_BYTE);
	binary_key = toBinary(key);
	//binary_key = generateBinaryString(BLOCK_SIZE);
	cout << "\n Random Key is :" << key;
	cout << "\n Random Key in Binary is :" << binary_key;
 	cout << "\n Binary Key Length is " << binary_key.length() << " ";
	//cout << "\n bin" << toBinary(" ") << " bits";
	// k+ = binary_key
	
	// ipad generation
	string ipad =  repeat("00110110",BLOCK_SIZE_BYTE);//0x36
	cout <<"\n IPAD = "<<ipad;
	cout << "\n IPAD length :" <<ipad.length();
	
	string si = xoring(binary_key,ipad,ipad.length());
	cout << "\n Si : " << si;
	
	// opad generation
	string opad =  repeat("01011100",BLOCK_SIZE_BYTE);//0x5c
	cout <<"\n OPAD = "<<ipad;
	cout << "\n OPAD length :" <<opad.length();
	
	string s0 = xoring(binary_key,opad,opad.length());
	cout << "\n S0 : " << s0;
	
	// Input to Hash function is a plain text. so convert binary string to stream and to character

	string output = convertstringfrombinary(si);
	string input;
	input = output+main_msg;
	cout << "\n Input to the hash function : " << input;
	cout << "\n Input length : " << input.length() <<" ";
	string hash_op1 = md5(input);
	cout << "\n ################################################### HASHING ###################################################";
	cout << "\n Hashed Output using MD5 is "<<hash_op1;
	cout << "\n Hashed Output length is "<<hash_op1.length() <<" hex values , i.e " << hash_op1.length() *4 << " ";
	 

	// next step is s0(binary) + hash value(hex)
	// so do hex to binary
	string MD = hextobin(hash_op1);
	cout << "\n Hashed value binary : " << MD;
	cout << "\n Hashed value binary Length (in bits) : " << MD.length();
	 
	string new_input = s0 + MD;
	
	// Convert bit stream to plain text
	
	string output2 = convertstringfrombinary(new_input);
	cout << "\n New plain text input to second hash: " << output2;
	cout << "\n New plain text input LENGTH : "  << output2.length();
	string hash_op2 = md5(output2);
	cout << "\n ################################################### HASHING ###################################################";
	cout << "\n Hashed Output using MD5 is "<<hash_op2;
	cout << "\n Hashed Output length is "<<hash_op2.length() <<" hex values , i.e " << hash_op2.length() *4 << " ";
	
    return 0;
}