//#include <stdio.h>
#include <iostream>
#include <string>
#include <vector>
#include <stdlib.h>


#ifdef __linux__
    #include <sys/random.h>
#endif
//#include <string.h>


struct xorshift {
    uint64_t x;
};

/// @brief generates pseudo-random numbers
/// @param  xorshift_instance_ptr
/// @return uint64 random_number
uint64_t xorshift64(xorshift* xorshiftinstance){
    uint64_t a = xorshiftinstance->x;
    a ^= a << 13;
    a ^= a >> 17;
    a ^= a << 5;
    return xorshiftinstance->x=a;


}

// struct
unsigned int choice = 1;

int secrets (size_t x) {
    do {
        getrandom(&choice, sizeof(choice),  0);
        choice = choice %  x;
    } while(choice < 0);

   return 0;
}

int main() {
    unsigned int length_given_by_user = 1;
    std::string output_string = "";
    std::string end = "";
    //const std::string asym = "^1jkl˝^<2ASDFGHJKL3{[]}qwertzu4P5)=?iop6IO+@~ a7ERTZUsdfg8*QWhyx9cvbnm,0°!§$&/(.-<YXCVBNM;:_|" ;
    const size_t n = 255;

    std::cout << "Type in the length of the password you want to be generated(X to quit): ";
    //std::cin >> leni;
    if (!(std::cin >> length_given_by_user)) {
        std::cerr << "Input isn't expected format.\n";
        exit(1);          }
    

    output_string.resize(length_given_by_user);

   
   for(auto index : output_string) {
    secrets(n);
       output_string[len-1] = char(choice); // Use choice as an index to access the asym array
   }
   std::cout << output_string << "\n";
   //printf("%s\n", strb);
   do {
        std::cin >> end;
   //scanf("\n%c", &end);
   } while ("X" != end);

   return 0;
}             
