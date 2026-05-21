#include "set.hpp"

set::set() : bag(NULL)
{

}

set::set(searchable_bag &b)
{
    bag = &b;
}

set::set(const set& other)
{
    bag = other.bag;
}

set& set::operator=(const set& other)
{
    if(this != &other)
    {
        bag = other.bag;
    }
    return(*this);
}

bool set::has(int value) const
{
    return(bag->has(value));
}

void set::insert (int value)
{
    if(!bag->has(value))
        bag->insert(value);
}


void set::insert (int *data, int size)
{
    for(int i = 0;i < size;i++)
    {
        insert(data[i]);
    }
}

void set::print() const
{
    bag->print();
}

void set::clear()
{
    bag->clear();
}

searchable_bag &set::get_bag()const
{
    return *bag;
}