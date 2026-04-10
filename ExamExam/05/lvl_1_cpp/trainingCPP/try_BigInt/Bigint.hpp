#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <string>
#include <iostream>

class Bigint
{
    private :
            std::string max_value;
            void    trim();
            void    check_digit();
    public :
        Bigint();                   //defaut constructor
        Bigint(unsigned int nb);        //param constructor avec unsigned int comme demandé dans le sujet
        Bigint(const std::string &nb); // param constructor 
        Bigint(const Bigint &copy);     // copy constructor
        ~Bigint();

        const std::string &get_value() const; // recup value const

        Bigint  operator++(int);
        Bigint  &operator++();
        Bigint  &operator+=(const Bigint &other);
        Bigint  &operator=(const Bigint &other);
        Bigint  &operator<<=(int k);
        Bigint  &operator>>=(int k); 
        Bigint  &operator<<=(const Bigint &k);
        Bigint  &operator>>=(const Bigint &k);
};

std::ostream &operator<<(std::ostream &out, const Bigint &nb);
int compare_string(const std::string &str1, const std::string &str2);

bool operator==(const Bigint &str1, const Bigint &str2);
bool operator!=(const Bigint &str1, const Bigint &str2);
bool operator<(const Bigint &str1, const Bigint &str2);
bool operator<=(const Bigint &str1, const Bigint &str2);
bool operator>(const Bigint &str1, const Bigint &str2);
bool operator>=(const Bigint &str1, const Bigint &str2);

Bigint operator+(const Bigint &str1, const Bigint &str2);

Bigint operator<<(const Bigint &nb, int k);
Bigint operator>>(const Bigint &nb, int k);
Bigint operator<<(const Bigint &nb, const Bigint &k);
Bigint operator>>(const Bigint &nb, const Bigint &k);


#endif
