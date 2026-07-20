#include "hscan.hpp"
#include <stdexcept>

static int onMatch(unsigned int id, unsigned long long from,
                   unsigned long long to, [[maybe_unused]] unsigned int flags,
                   void *match_results) {
  auto *res = static_cast<std::vector<MatchResults> *>(match_results);
  res->push_back({id, from, to});
  return 0;
}

HScanner::HScanner(HSDatabasePtr db)
    : db_(std::move(db)) {
    hs_scratch_t* scratch = nullptr;
    if (hs_alloc_scratch(db_.get(), &scratch) != HS_SUCCESS) {
        throw std::runtime_error(
            "ogre_hscan_scanner: Failed to allocate scratch\n");
    }
    scratch_.reset(scratch);
}

std::vector<MatchResults> HScanner::scan(const std::string& target_data) {
    std::vector<MatchResults> res;

    hs_scan(
        db_.get(),
        target_data.c_str(),
        static_cast<u32>(target_data.length()),
        0,
        scratch_.get(),
        onMatch,
        &res
    );

    return res;
}

void HScanBuilder::add(const std::string &pattern, u32 id, u32 flags) {
  patterns_.push_back(pattern);
  ids_.push_back(id);
  flags_.push_back(flags);
}

hs_database_t *HScanBuilder::build() {
  if (patterns_.empty()) {
    throw std::runtime_error(
        "ogre_hscan_build: No patterns added to builder\n");
  }

  // TODO: Refactor
  std::vector<const char *> c_patterns;
  for (const auto &p : patterns_) {
    c_patterns.push_back(p.c_str());
  }

  hs_database_t *db = nullptr;
  hs_compile_error_t *compile_error = nullptr;
  hs_error_t res = hs_compile_multi(
      c_patterns.data(), flags_.data(), ids_.data(), c_patterns.size(),
      HS_MODE_BLOCK, nullptr, &db, &compile_error);
  if (res != HS_SUCCESS) {
    std::string error_msg =
        compile_error ? compile_error->message : "Unknown error";
    hs_free_compile_error(compile_error);
    throw std::runtime_error("orgre_hscan_build: Hyperscan Compile Failed\n" +
                             error_msg);
  }
  return db;
}
