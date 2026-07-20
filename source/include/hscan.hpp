#ifndef OGRE_HSCAN_HPP
#define OGRE_HSCAN_HPP

#include "base.hpp"
#include <memory>
#include <string>
#include <hs/hs.h>
#include <vector>


struct MatchResults final {
    u32 id;
    u64 from;
    u64 to;
};

class HScanBuilder {
public:
    void add(const std::string& pattern, u32 id, u32 flags = HS_FLAG_DOTALL);
    hs_database_t* build();
private:
    std::vector<std::string> patterns_;
    std::vector<u32> ids_;
    std::vector<u32> flags_;
};

struct HSDatabaseDeleter final {
    void operator()(hs_database_t* db) const noexcept { hs_free_database(db); }
};

struct HSScratchDeleter final {
    void operator()(hs_scratch_t* scratch) const noexcept { hs_free_scratch(scratch); }
};

using HSDatabasePtr = std::unique_ptr<hs_database_t, HSDatabaseDeleter>;
using HSScratchPtr = std::unique_ptr<hs_scratch_t, HSScratchDeleter>;

class HScanner {
public:
    explicit HScanner(HSDatabasePtr db);

    std::vector<MatchResults> scan(const char* target_data, size_t length);

private:
    HSDatabasePtr db_;
    HSScratchPtr scratch_;
};


#endif
