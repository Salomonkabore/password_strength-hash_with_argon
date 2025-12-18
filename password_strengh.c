#include<stdio.h>
#include<string.h>
#include<ctype.h> 
#include<math.h>
#include<argon2.h>

#define SALTLEN 16
#define HASHLEN 32
#define ARGON2_OK 0



int main(){

//user input with fgets
char password[100];
printf("Enter your password: ");
fgets(password, sizeof(password), stdin);
//remove newline character if present
size_t len = strlen(password);
if(len > 0 && password[len - 1] == '\n'){
    password[len - 1] = '\0';
}



//classify password strengh classic method
//scan password with ctypes
int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
for(int i = 0; password[i]; i++){
    if  (isupper(password[i])){
        hasUpper += 1;
    } else if (islower(password[i])){
        hasLower += 1;
    } else if (isdigit(password[i])){
        hasDigit += 1;
    } else if (ispunct(password[i])){
        hasSpecial += 1;
    }
}
int strength = hasUpper + hasLower + hasDigit + hasSpecial;
if (strength >= 4 && len >= 8){
    printf("Strong Password by the classic method\n");
}else if (strength >= 3 && len >= 6){
    printf("Moderate Password by the classic method\n");
}else{ 
    printf("Weak Password by the classic method\n");
}




//password strength with entropy 
//entropy = log2(possible_characters^length) = length * log2(possible_characters)

for(int i = 0; password[i]; i++){
    if  (isupper(password[i])){
        hasUpper = 1;
    } else if (islower(password[i])){
        hasLower = 1;
    } else if (isdigit(password[i])){
        hasDigit = 1;
    } else if (ispunct(password[i])){
        hasSpecial = 1;
    }
}
double entropy = 0;

entropy = len*(log2((hasUpper * 26) + (hasLower * 26) + (hasDigit * 10) + (hasSpecial * 32)));
if (entropy >= 75){
    printf("Strong Password by the entropy method\n");
}else{
    printf("Moderate Password by the entropy method\n");
}





//password hashing with Argon2id
char encoded[128];
char salt[SALTLEN];
  

FILE *f = fopen("/dev/urandom", "rb");
fread(salt, 1, SALTLEN, f);
fclose(f);//generate random salt

argon2id_hash_encoded(
    2, 65536, 1,
    password, strlen(password),
    salt, SALTLEN,
    HASHLEN,
    encoded, sizeof(encoded)
);//hash the password

int result = argon2id_verify(
    encoded,
    password,
    strlen(password)
);//verify the password

if (result != ARGON2_OK) {
    printf("Argon2 error");
}else{ printf("Password hashed successfully \n");
}//verify when users logs in  


return 0;
}



   