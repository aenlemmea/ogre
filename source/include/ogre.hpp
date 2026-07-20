#ifndef OGRE_OGRE_HH
#define OGRE_OGRE_HH

#include "base.hpp"
#include "opts.hpp"

class Ogre {
    Options opts;
    i32 parse_arguments(i32 argc, char** argv);
public:
    i32 run(int argc, char** argv);
};

#endif
