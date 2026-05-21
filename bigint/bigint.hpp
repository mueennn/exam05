#ifndef BIGINT
#define BIGINT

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
        
        std::string getstr()const;

        bigint operator+(const bigint& obj)const;
};

std::ostream& operator<<(std::ostream& output,const bigint& obj);

#endif