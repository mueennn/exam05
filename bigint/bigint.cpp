#include "bigint.hpp"

bigint::bigint()
{
    this->str = "0";
}

bigint::bigint(unsigned int num)
{
    std::stringstream ss;
    ss << num;
    this->str = ss.str();
}

bigint::bigint(const bigint& source)
{
    *this = source;
}

bigint& bigint::operator=(const bigint& source)
{
    if(this != &source)
    {
        this->str = source.str;
    }
    return(*this);
}

std::string bigint::getstr()const
{
    return(this->str);
}

bigint bigint::operator+(const bigint& obj)const
{
    bigint result;
    int i = this->str.length();
    int j = obj.str.length();
    int carry = 0;
    while(i >= 0 || j >= 0 || carry)
    {
        int sum;
        if(i >= 0)
            sum += result.str[i--] - '0';
        else if(j >= 0)
            sum += result.str[j--] - '0';
        result.str
    }
}
std::ostream& operator<<(std::ostream& output,const bigint& obj)
{
    output << obj.getstr();
    return(output);
}