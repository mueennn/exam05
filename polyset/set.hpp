#ifndef SET_HPP
#define SET_HPP

#include <stdio.h>
#include "searchable_bag.hpp"

class set
{
    private:
        searchable_bag *bag;
    public:
        set();
        set(searchable_bag &b);
        set(const set& other);
        set& operator=(const set& other);

        bool has(int value) const;

        void insert (int value);
	    void insert (int *data, int size);
	    void print() const;
	    void clear();

        searchable_bag &get_bag()const;
};

#endif