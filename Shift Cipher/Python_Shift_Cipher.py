"""
Author : Akash B (CS22M504)
How to Run : Open cmd -> Python Python_Shift_Cipher.py

The Input is directly embedded to a string

ciphertext = "xultpaajcxitltlxaarpjhtiwtgxktghidhipxciwtvgtpilpitghlxiwiwtxgqadds"

Sample Output:

C:\MTech\Cryptography\Assignment_01_CS22M504\Shift Cipher>python Python_Shift_Cipher.py

-----------------
Brute Force Approach
-----------------

01:  YVMUQBBKDYJUMUMYBBSQKIUJXUHYLUHIJEIJQYDJXUWHUQJMQJUHIMYJXJXUYHRBEET
02:  ZWNVRCCLEZKVNVNZCCTRLJVKYVIZMVIJKFJKRZEKYVXIVRKNRKVIJNZKYKYVZISCFFU
03:  AXOWSDDMFALWOWOADDUSMKWLZWJANWJKLGKLSAFLZWYJWSLOSLWJKOALZLZWAJTDGGV
04:  BYPXTEENGBMXPXPBEEVTNLXMAXKBOXKLMHLMTBGMAXZKXTMPTMXKLPBMAMAXBKUEHHW
05:  CZQYUFFOHCNYQYQCFFWUOMYNBYLCPYLMNIMNUCHNBYALYUNQUNYLMQCNBNBYCLVFIIX
06:  DARZVGGPIDOZRZRDGGXVPNZOCZMDQZMNOJNOVDIOCZBMZVORVOZMNRDOCOCZDMWGJJY
07:  EBSAWHHQJEPASASEHHYWQOAPDANERANOPKOPWEJPDACNAWPSWPANOSEPDPDAENXHKKZ
08:  FCTBXIIRKFQBTBTFIIZXRPBQEBOFSBOPQLPQXFKQEBDOBXQTXQBOPTFQEQEBFOYILLA
09:  GDUCYJJSLGRCUCUGJJAYSQCRFCPGTCPQRMQRYGLRFCEPCYRUYRCPQUGRFRFCGPZJMMB
10:  HEVDZKKTMHSDVDVHKKBZTRDSGDQHUDQRSNRSZHMSGDFQDZSVZSDQRVHSGSGDHQAKNNC
11:  IFWEALLUNITEWEWILLCAUSETHERIVERSTOSTAINTHEGREATWATERSWITHTHEIRBLOOD <--- Valid Plain Text String
12:  JGXFBMMVOJUFXFXJMMDBVTFUIFSJWFSTUPTUBJOUIFHSFBUXBUFSTXJUIUIFJSCMPPE
13:  KHYGCNNWPKVGYGYKNNECWUGVJGTKXGTUVQUVCKPVJGITGCVYCVGTUYKVJVJGKTDNQQF
14:  LIZHDOOXQLWHZHZLOOFDXVHWKHULYHUVWRVWDLQWKHJUHDWZDWHUVZLWKWKHLUEORRG
15:  MJAIEPPYRMXIAIAMPPGEYWIXLIVMZIVWXSWXEMRXLIKVIEXAEXIVWAMXLXLIMVFPSSH
16:  NKBJFQQZSNYJBJBNQQHFZXJYMJWNAJWXYTXYFNSYMJLWJFYBFYJWXBNYMYMJNWGQTTI
17:  OLCKGRRATOZKCKCORRIGAYKZNKXOBKXYZUYZGOTZNKMXKGZCGZKXYCOZNZNKOXHRUUJ
18:  PMDLHSSBUPALDLDPSSJHBZLAOLYPCLYZAVZAHPUAOLNYLHADHALYZDPAOAOLPYISVVK
19:  QNEMITTCVQBMEMEQTTKICAMBPMZQDMZABWABIQVBPMOZMIBEIBMZAEQBPBPMQZJTWWL
20:  ROFNJUUDWRCNFNFRUULJDBNCQNARENABCXBCJRWCQNPANJCFJCNABFRCQCQNRAKUXXM
21:  SPGOKVVEXSDOGOGSVVMKECODROBSFOBCDYCDKSXDROQBOKDGKDOBCGSDRDROSBLVYYN
22:  TQHPLWWFYTEPHPHTWWNLFDPESPCTGPCDEZDELTYESPRCPLEHLEPCDHTESESPTCMWZZO
23:  URIQMXXGZUFQIQIUXXOMGEQFTQDUHQDEFAEFMUZFTQSDQMFIMFQDEIUFTFTQUDNXAAP
24:  VSJRNYYHAVGRJRJVYYPNHFRGUREVIREFGBFGNVAGURTERNGJNGREFJVGUGURVEOYBBQ
25:  WTKSOZZIBWHSKSKWZZQOIGSHVSFWJSFGHCGHOWBHVSUFSOHKOHSFGKWHVHVSWFPZCCR

-----------------
Statistical Attack
-----------------

IFWEALLUNITEWEWILLCAUSETHERIVERSTOSTAINTHEGREATWATERSWITHTHEIRBLOOD

"""

import string, collections, re

def fn_gen_key(rotate):
    return zip(string.ascii_lowercase, string.ascii_uppercase[rotate:] + string.ascii_uppercase[:rotate])

def fn_get_cipher_letters(ciphertext):
    ciphertext_nopunc = re.sub(r"\W+", "", ciphertext)
    letter_freqs = collections.Counter(ciphertext_nopunc)
    return [i[0] for i in letter_freqs.most_common()]

def decipher(ciphertext, rotate):
    key = fn_gen_key(rotate)
    for x, y in key:
        ciphertext = ciphertext.replace(x, y)
    return ciphertext

# Key by key decryption untill we find a meaningful text
def M1_brute_force_method(ciphertext):
    print ("\n-----------------")
    print ("Brute Force Approach")
    print ("-----------------\n")
    for rotate in range(1, 26):
        arrow = "<--- Valid Plain Text String (in readable format)" if rotate == 11 else ""
        print ("{rotate:02d}: ".format(rotate=rotate), decipher(ciphertext, rotate), arrow)

# Statistical attack based on most freq used character - e
def M2_statistical_analysis(ciphertext):
    print ("\n-----------------")
    print ("Statistical Attack")
    print ("-----------------\n")
    most_common_letter = fn_get_cipher_letters(ciphertext)[0]
    rotate = (ord('e') - ord(most_common_letter)) % 26
    print (decipher(ciphertext, rotate))

if __name__ == "__main__":
    ciphertext = "xultpaajcxitltlxaarpjhtiwtgxktghidhipxciwtvgtpilpitghlxiwiwtxgqadds"
    #Method 1 by Brute Force
    M1_brute_force_method(ciphertext)
    #Method 2 by Statistical Attack
    M2_statistical_analysis(ciphertext)
    



