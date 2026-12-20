#pragma once
// SPDX-FileCopyrightText: 2025 Nessan Fitzmaurice <nzznfitz+gh@icloud.com>
// SPDX-License-Identifier: MIT

/// @file
/// Some utility functions for reading and writing files.

#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace utilities {

/// Reads the entire contents of a file into a `std::string`.
///
/// Returns `std::nullopt` if the file cannot be opened or read.
///
/// # Example
/// ```
/// auto path = std::filesystem::temp_directory_path() / "utilities_test.txt";
/// confirm(utilities::write_file(path, "hello world"));
/// auto text = utilities::read_file(path);
/// confirm(text.has_value());
/// confirm_eq(*text, "hello world");
/// std::filesystem::remove(path);
/// ```
inline std::optional<std::string>
read_file(const std::filesystem::path& path)
{
    std::ifstream file{path, std::ios::binary};
    if (!file) return std::nullopt;

    std::ostringstream buffer;
    buffer << file.rdbuf();
    if (!file && !file.eof()) return std::nullopt;

    return buffer.str();
}

/// Reads all lines from a file into a `std::vector<std::string>`.
///
/// By default, empty lines are kept (`skip_empty = false`). Set `skip_empty = true` to skip blank lines.
/// Returns `std::nullopt` if the file cannot be opened.
///
/// # Example
/// ```
/// auto path = std::filesystem::temp_directory_path() / "utilities_lines.txt";
/// confirm(utilities::write_file(path, "line 1\n\nline 2\n"));
/// auto lines = utilities::read_lines(path, true);
/// confirm(lines.has_value());
/// confirm_eq(lines->size(), 2uz);
/// confirm_eq((*lines), "line 1");
/// confirm_eq((*lines), "line 2");
/// std::filesystem::remove(path);
/// ```
inline std::optional<std::vector<std::string>>
read_lines(const std::filesystem::path& path, bool skip_empty = false)
{
    std::ifstream file{path};
    if (!file) return std::nullopt;

    std::vector<std::string> lines;
    std::string              line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') { line.pop_back(); }
        if (skip_empty && line.empty()) continue;
        lines.push_back(std::move(line));
    }
    return lines;
}

/// Writes `content` to a file, overwriting any existing contents.
///
/// Returns `true` on success and `false` if the file cannot be opened or written.
inline bool
write_file(const std::filesystem::path& path, std::string_view content)
{
    std::ofstream file{path, std::ios::binary};
    if (!file) return false;

    file.write(content.data(), static_cast<std::streamsize>(content.size()));
    return static_cast<bool>(file);
}

/// Appends `content` to the end of a file.
///
/// Returns `true` on success and `false` if the file cannot be opened or written.
inline bool
append_file(const std::filesystem::path& path, std::string_view content)
{
    std::ofstream file{path, std::ios::binary | std::ios::app};
    if (!file) return false;

    file.write(content.data(), static_cast<std::streamsize>(content.size()));
    return static_cast<bool>(file);
}

} // namespace utilities
