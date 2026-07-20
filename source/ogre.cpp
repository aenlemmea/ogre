#include "ogre.hpp"
#include "base.hpp"
#include "display.hpp"
#include "hscan.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

i32 Ogre::parse_arguments(i32 argc, char **argv) {
  // argv[0] is program name
  for (i32 arg_index = 1; arg_index < argc; arg_index += 1) {
    std::string_view arg = argv[arg_index];
    if (arg == "-F" || arg == "--fixed-strings") {
      opts.fixed_strings = true;
    } else if (arg == "-r" || arg == "--recursive" || arg == "-R") {
      opts.recurse_subdir = true;
    } else if (arg == "-v" || arg == "--invert-match") {
      opts.display_mode = DisplayMode::InvertedStrict;
    } else if (arg == "-e" || arg == "--regexp") {
      if (arg_index + 1 < argc) {
        opts.patterns.emplace_back(argv[++arg_index]);
      } else {
        printf("ogre: option requires an argument -- '%.*s'\n",
               static_cast<int>(arg.length()), arg.data());
        return -1;
      }
    } else if (arg.starts_with("-")) {
      printf("ogre: invalid option -- '%.*s'\n", static_cast<int>(arg.length()),
             arg.data());
      return -1;
    } else {
      if (opts.patterns.empty()) {
        opts.patterns.emplace_back(arg);
      } else {
        opts.filenames.emplace_back(arg);
      }
    }
  }
  return 0;
}

i32 Ogre::run(int argc, char **argv) {
  if (i32 res = parse_arguments(argc, argv); res != 0) {
    return res;
  }

  if (opts.patterns.empty()) {
    puts("Usage: ogre [OPTION]... PATTERNS [FILE]...\n");
    return 1;
  }

  // Build Patterns
  HSDatabasePtr db;
  try {
    HScanBuilder builder;
    u32 flags = HS_FLAG_SOM_LEFTMOST;

    u32 current_id = 1;
    for (const auto &pattern : opts.patterns) {
      builder.add(pattern, current_id++, flags);
    }
    db = HSDatabasePtr(builder.build());
  } catch (const std::exception &e) {
    printf("ogre: Fatal Error %s\n", e.what());
    return 1;
  }

  std::vector<std::string> final_files;

  if (opts.recurse_subdir) {
    if (opts.filenames.empty()) {
      opts.filenames.push_back(".");
    }
    for (const auto &path : opts.filenames) {
      if (std::filesystem::is_directory(path)) {
        for (const auto &entry :
             std::filesystem::recursive_directory_iterator(path)) {
          if (entry.is_regular_file()) {
            final_files.push_back(entry.path().string());
          }
        }
      } else {
        final_files.push_back(path);
      }
    }
  } else {
      final_files = opts.filenames;
  }

  // Scan
  HScanner scanner(std::move(db));
  if (opts.filenames.empty() && !opts.recurse_subdir) {
    puts("Waiting for standard input");
    std::string content{std::istreambuf_iterator<char>(std::cin),
                        std::istreambuf_iterator<char>()};
    auto matches = scanner.scan(content);
    if (!matches.empty()) {
      display_highlighted(content, matches);
    }
    return 0;
  }

  for (const auto &filename : final_files) {
    std::ifstream file{filename};
    if (!file.is_open()) {
      printf("ogre: '%s' no such file or directory\n", filename.c_str());
      continue;
    }

    std::string content{std::istreambuf_iterator<char>(file),
                        std::istreambuf_iterator<char>()};
    file.close();
    auto matches = scanner.scan(content);
    if (!matches.empty()) {
      if (opts.filenames.size() > 1) {
        printf("\033[35;1m%s\033[0m:\n", filename.c_str());
      }
      display_highlighted(content, matches);
    }
  }
  return 0;
}
