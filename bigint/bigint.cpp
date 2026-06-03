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

std::string bigint::getStr()const
{
    return(this->str);
}

bigint bigint::operator+(const bigint& obj)const
{
    bigint result;
    result.str.clear();
    int i = this->str.size() - 1;
    int j = obj.str.size() - 1;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry)
    {
        int sum = carry;
        if(i >= 0)
            sum += this->str[i--] - '0';
        if(j >= 0)
            sum += obj.str[j--] - '0';
        result.str.insert(result.str.begin(),(sum % 10) + '0');
        carry = sum / 10;
    }
    return(result);
}

bigint& bigint::operator+=(const bigint& obj)
{
    *this = *this + obj;
    return(*this);
}

bigint& bigint::operator++()
{
    *this = *this + bigint(1);
    return(*this);
}

bigint bigint::operator++(int)
{
    bigint temp = *this;
    *this = *this + bigint(1);
    return(temp);
}

bigint bigint::operator<<(unsigned int num)const
{
    if(this->str == "0")
        return bigint(0);
    bigint temp = *this;
    temp.str.append(num,'0');
    return temp;
}

bigint bigint::operator>>(unsigned int num)const
{
    bigint temp = *this;
    if(num >= this->str.size())
        temp.str = "0";
    else
        temp.str.erase(temp.str.size() - num,num);
    return temp;
}

bigint& bigint::operator<<=(unsigned int num)
{
    *this = *this << num;
    return(*this);
}

bigint& bigint::operator>>=(unsigned int num)
{
    *this = *this >> num;
    return(*this);
}

unsigned int strtouint(std::string str)
{
    std::stringstream ss(str);
    unsigned int res;
    ss >> res;
    return(res);
}

bigint bigint::operator<<(const bigint& obj)const
{
    bigint temp;
    temp = *this << strtouint(obj.str);
    return(temp);
}

bigint bigint::operator>>(const bigint& obj)const
{
    bigint temp;
    temp = *this >> strtouint(obj.str);
    return(temp);
}

bigint& bigint::operator<<=(const bigint& obj)
{
    *this = *this << strtouint(obj.str);
    return(*this);
}

bigint& bigint::operator>>=(const bigint& obj)
{
    *this = *this >> strtouint(obj.str);
    return(*this);
}

bool bigint::operator==(const bigint& obj)const
{
    if(this->str == obj.str)
        return true;
    return false;
}

bool bigint::operator!=(const bigint& obj)const
{
    return(!(*this == obj));
}

bool bigint::operator<(const bigint& obj)const
{
    if(this->str.size() != obj.str.size())
        return(this->str.size() < obj.str.size());
    return(this->str < obj.str);
}

bool bigint::operator>(const bigint& obj)const
{
    if(this->str.size() != obj.str.size())
        return(this->str.size() > obj.str.size());
    return(this->str > obj.str);
}
bool bigint::operator<=(const bigint& obj)const
{
    return((*this < obj) || (*this == obj));
}

bool bigint::operator>=(const bigint& obj)const
{
    return((*this > obj) || (*this == obj));
}

std::ostream& operator<<(std::ostream& output,const bigint& obj)
{
    output << obj.getStr();
    return(output);
}