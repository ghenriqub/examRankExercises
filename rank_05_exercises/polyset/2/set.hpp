#pragma once

#include "given_files/searchable_bag.hpp"

class set {
    private:
        searchable_bag& _bag;
    public:
        set() = delete;
        set(const set& bag);
        ~set();
        set(const searchable_bag& other);
        set& operator=(const searchable_bag& other);

        void    insert(int);
        void    insert(int *, int);
        void    print() const;
        void    clear();
        bool    has(int) const;

        const searchable_bag& get_bag() const;
};
