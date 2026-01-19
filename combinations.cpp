#include "combinations.hpp"

#include <iostream>
#include <vector>
#include <numeric>

// print out a range separated by commas,
//    return number of values printed.
template <class It>
unsigned
display(It begin, It end)
{
    unsigned r = 0;
    if (begin != end)
    {
        std::cout << *begin;
        ++r;
        for (++begin; begin != end; ++begin)
        {
            std::cout << ", " << *begin;
            ++r;
        }
    }
    return r;
}

// functor called for each combination.
class f
{
    unsigned len;
    std::uint64_t count;
public:
    explicit f(unsigned l) : len(l), count(0) {}

    template <class It>
        bool operator()(It first, It last)  // called for each permutation
        {
            // count the number of times this is called
            ++count;
            // print out [first, mid) surrounded with [ ... ]
            std::cout << "[ ";
            unsigned r = display(first, last);
            // If [mid, last) is not empty, then print it out too
            //     prefixed by " | "
            if (r < len)
            {
                std::cout << " | ";
                display(last, std::next(last, len - r));
            }
            std::cout << " ]\n";
            return false;
        }

//     operator std::uint64_t() const {return count;}
};

int main()
{
    const int r = 2;
    const int n = 9;
    std::vector<int> v(n);
    std::iota(v.begin(), v.end(), 1);
    std::uint64_t count = for_each_combination(v.begin(),
                                               v.begin() + r,
                                               v.end(),
                                               f(v.size()));
	std::cout << "Found " << count << " combinations" << std::endl;
}

