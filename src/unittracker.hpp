#ifndef UNITTRACKER_HPP
#define UNITTRACKER_HPP

#include <string>

namespace ssphere::unittracker {

/**
 * The unittracker class keeps track of the state in a single unit
 */
class unittracker {
private:
public:
    enum help {

    };
    /**
	 * Create a unit tracker
	 */
    unittracker(const std::string &mac);
    ~unittracker();
};

}// namespace ssphere::unittracker

#endif// UNITTRACKER
