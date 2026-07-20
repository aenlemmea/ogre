#ifndef OGRE_OPTS_HPP
#define OGRE_OPTS_HPP

#include <vector>
#include <string>
#include "display.hpp"

struct Options {
    bool fixed_strings{false};
    bool recurse_subdir{false};
    
    DisplayMode display_mode{DisplayMode::Highlighted};
    
    std::vector<std::string> filenames;
    std::vector<std::string> patterns;
};

#endif
