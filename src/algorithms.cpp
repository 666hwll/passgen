
// includes
#include <windows.h>
#include <wincrypt.h>

#include <iostream>
// end of includes

class RandomNumberGenerator{
    private:
        int current_random_number;

    public:
        RandomNumberGenerator(): current_random_number{0} {};

        virtual int generate_random_number(int min, int max) {
            int arithmetic_average = min + max;
            arithmetic_average /= 2;
            return arithmetic_average;
        }

        ~RandomNumberGenerator(){}

};

class AgnosticRNG : public RandomNumberGenerator {
    // something in the c++ crypto std.
    public:
        int generate_random_number(int min, int max) override {
            int random_number;
            return random_number;
        }

};

class IntelRNG : public RandomNumberGenerator {
    //https://en.wikipedia.org/wiki/RDRAND
    public:
        int generate_random_number(int min, int max) override {
            return -1;
        }

};

class InternetRNG : public RandomNumberGenerator {
    // https://en.wikipedia.org/wiki/Random.org
    public:
        int generate_random_number(int min, int max) override {
            return -1;
        }

};

/*class YarrowRNG : public RandomNumberGenerator {
    //https://en.wikipedia.org/wiki/Yarrow_algorithm
    public:
        int generate_random_number(int min, int max) override {
            return -1;
        }

};



class YarrowRNG : public RandomNumberGenerator {
    //https://en.wikipedia.org/wiki/Fortuna_(PRNG)
    public:
        int generate_random_number(int min, int max) override {
            return -1;
        }

};
*/
class WindowsRNG : public RandomNumberGenerator {
    // https://en.wikipedia.org/wiki/CryptGenRandom
    private:
        HCRYPTPROV provider = 0;

    public:
        bool init_provider() {
            if(CryptAcquireContextA(&provider, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)) {
                return true;
            }
            return false;

        }

        

        int generate_random_number(int min, int max) override {
            int length = max - min;
            BYTE puffer[1] = {0};
            if(init_provider()) {
                while(puffer[0] < min) {
                    if(CryptGenRandom(provider, 1, puffer)) {

                    }
                }
                return (puffer[0] % max);
                
                
            }
            return -1;

        }

        ~WindowsRNG() {
    //        BOOL CryptReleaseContext()
  //[in] HCRYPTPROV hProv,
  //[in] DWORD      dwFlags
               if (provider) {
        CryptReleaseContext(provider, 0);
    }
        }
};

class LinuxRNG : public RandomNumberGenerator {
    //https://en.wikipedia.org/wiki//dev/random
    // or
    // https://docs.kernel.org/crypto/api-rng.html
    public:
        int generate_random_number(int min, int max) override {
            return -1;
        }

};

int main() {
    WindowsRNG p1;
    std::cout << "Random number: " << p1.generate_random_number(0, 5) << "\n";

}