#ifndef OGRE_DISPLAY_HPP
#define OGRE_DISPLAY_HPP

#include "hscan.hpp"
#include <cstdio>
#include <string>
#include <vector>

enum class DisplayMode {
  Highlighted,       // Normal colored grep
  HighlightedStrict, // grep -o (only matching parts)
  InvertedStrict,    // grep -v (lines without matches)
  Inverted,          // Show all, but matches are masked with red <>
  HighlightedTabular // Table format with metadata
};

struct DisplayBox {
private:
  void display_highlighted(const std::string &text,
                           const std::vector<MatchResults> &matches);
  void display_highlighted_strict(const std::string &text,
                                  const std::vector<MatchResults> &matches);
  void display_inverted_strict(const std::string &text,
                               const std::vector<MatchResults> &matches);
  void display_inverted_sentinel(const std::string &text,
                                 const std::vector<MatchResults> &matches);
  void display_tabular(const std::string &text,
                       const std::vector<MatchResults> &matches);

public:
  void display_results(const std::string &text,
                       const std::vector<MatchResults> &matches,
                       DisplayMode mode) {
    switch (mode) {
      using enum DisplayMode;
    case Highlighted:
      display_highlighted(text, matches);
      break;
    case HighlightedStrict:
      display_highlighted_strict(text, matches);
      break;
    case InvertedStrict:
      display_inverted_strict(text, matches);
      break;
    case Inverted:
      display_inverted_sentinel(text, matches);
      break;
    case HighlightedTabular:
      display_tabular(text, matches);
      break;
    }
  }
};

inline void display_highlighted(std::string_view text,
                                const std::vector<MatchResults> &matches) {
  if (matches.empty()) {
    fwrite(text.data(), 1, text.size(), stdout);
    return;
  }

  const std::string COLOR_RED = "\033[31;1m";
  const std::string COLOR_RESET = "\033[0m";

  u64 current_pos = 0;

for (const auto& match : matches) {
        if (match.from < current_pos) continue;

        if (match.from > current_pos) {
            fwrite(text.data() + current_pos, 1, match.from - current_pos, stdout);
        }
        
        fwrite(COLOR_RED.data(), 1, COLOR_RED.size(), stdout);
        fwrite(text.data() + match.from, 1, match.to - match.from, stdout);
        fwrite(COLOR_RESET.data(), 1, COLOR_RESET.size(), stdout);
        
        current_pos = match.to;
    }

    if (current_pos < text.size()) {
        fwrite(text.data() + current_pos, 1, text.size() - current_pos, stdout);
    }
    
    fputc('\n', stdout);
}

/*
  TODO
  Display modes:
   Highlighted -> Show the matched text in red, rest is displayed
   HighlightedStrict -> Show only matched text in red
   InvertedStrict -> Show the non matched text
   Inverted -> Show the non matched text but with <> as sentinel markers in red
  for matched HighlightedTabular -> Show only matched text in a table with from,
  to and line number
*/

#endif
