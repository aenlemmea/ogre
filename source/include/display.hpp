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

inline void display_highlighted(const std::string &text,
                                const std::vector<MatchResults> &matches) {
  if (matches.empty()) {
    puts(text.c_str());
    return;
  }

  const std::string COLOR_RED = "\033[31;1m";
  const std::string COLOR_RESET = "\033[0m";

  std::string output;
  u64 current_pos = 0;

  for (const auto &match : matches) {
    // Append text BEFORE the match
    if (match.from > current_pos) {
      output.append(text, current_pos, match.from - current_pos);
    }

    // Append the highlighted match
    output += COLOR_RED;
    output.append(text, match.from, match.to - match.from);
    output += COLOR_RESET;

    current_pos = match.to;
  }

  // Append any remaining text after the last match
  if (current_pos < text.length()) {
    output.append(text, current_pos, std::string::npos);
  }

  puts(output.c_str());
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
