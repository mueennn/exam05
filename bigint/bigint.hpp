#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <stdint.h>
#include <string>
#include <sstream>
#include <iostream>

class bigint
{
    private:
        std::string str;
    public:
        bigint();
        bigint(unsigned int num);
        bigint(const bigint& source);
        bigint& operator=(const bigint& source);

        std::string getStr()const;

        bigint operator+(const bigint& obj)const;
        bigint& operator+=(const bigint& obj);

        bigint& operator++();
        bigint operator++(int);

        bigint operator<<(unsigned int num)const;
        bigint operator>>(unsigned int num)const;
        bigint& operator<<=(unsigned int num);
        bigint& operator>>=(unsigned int num);

        bigint operator<<(const bigint& obj)const;
        bigint operator>>(const bigint& obj)const;
        bigint& operator<<=(const bigint& obj);
        bigint& operator>>=(const bigint& obj);

        bool operator==(const bigint& obj)const;
        bool operator!=(const bigint& obj)const;
        bool operator<(const bigint& obj)const;
        bool operator>(const bigint& obj)const;
        bool operator<=(const bigint& obj)const;
        bool operator>=(const bigint& obj)const;

};

std::ostream& operator<<(std::ostream& output,const bigint& obj);

#endif