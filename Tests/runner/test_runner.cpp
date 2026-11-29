/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: test_runner.cpp
* Description: Data-driven corpus test runner for mind-the-ast rules.
*
* Comment: For each corpus .c or .cpp, the expected violations are declared
*          inline with '//@ R###' markers on the offending line.
********************************************************************************
*/

#include <cctype>
#include <cstdint>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include <analyzer/analyzer.hpp>
#include <catalog/catalog.hpp>
#include <violation/violation.hpp>

namespace fs = std::filesystem;

namespace
{
    using Expected = std::pair<uint32_t, std::string>; // (line, rule_id)

    bool is_rule_id(const std::string& token)
    {
        if (token.size() < 2U || token[0] != 'R')
        {
            return false;
        }
        for (std::size_t i = 1U; i < token.size(); ++i)
        {
            if (std::isdigit(static_cast<unsigned char>(token[i])) == 0)
            {
                return false;
            }
        }
        return true;
    }

    // A fixture that emulates a Boolean type says so with '//@boolean-type <name>',
    // the same thing 'mind-the-ast analyse --boolean-type' says. Without it only _Bool is
    // essentially Boolean, which is what every other fixture assumes.
    std::string parse_boolean_type(const fs::path& file)
    {
        std::ifstream stream(file);
        std::string   line;
        std::string   name;

        while (std::getline(stream, line))
        {
            const std::size_t marker = line.find("//@boolean-type");
            if (marker == std::string::npos)
            {
                continue;
            }

            std::istringstream tokens(line.substr(marker + 15U));
            if (tokens >> name)
            {
                return name;
            }
        }
        return std::string();
    }

    // A whole-program group that asks Rule 2.5 of its headers' macros says so with
    // '//@unused-header-macros' in any of its files -- the same thing 'mind-the-ast analyse
    // --unused-header-macros' says. Without it a group is analysed as an ordinary run
    // is, the main files' macros answered per unit and the headers' not asked at all.
    bool asks_unused_header_macros(const fs::path& file)
    {
        std::ifstream stream(file);
        std::string   line;

        while (std::getline(stream, line))
        {
            if (line.find("//@unused-header-macros") != std::string::npos)
            {
                return true;
            }
        }
        return false;
    }

    // A fixture that needs a later language standard than the default says so with
    // '//@std <flag>', for example '//@std c++23'.
    //
    // The default is C++17, and holding every C++ fixture there hid a crash for as long
    // as C++ has been analysed: <compare> and <concepts> do not exist before C++20, and
    // the dependent expressions they are built from took the whole analyser down. A
    // corpus that cannot reach a language feature cannot test the code that meets it.
    std::string parse_standard(const fs::path& file)
    {
        std::ifstream stream(file);
        std::string   line;
        std::string   flag;

        while (std::getline(stream, line))
        {
            const std::size_t marker = line.find("//@std");
            if (marker == std::string::npos)
            {
                continue;
            }

            std::istringstream tokens(line.substr(marker + 6U));
            if (tokens >> flag)
            {
                return flag;
            }
        }
        return std::string();
    }

    // The language a fixture is written in, from its extension. Everything else
    // about the two runs is identical, which is the point: a twin rule is one
    // detector and the fixtures differ only in the standard they are compiled to.
    bool is_cpp_fixture(const fs::path& file)
    {
        const std::string extension = file.extension().string();
        return (extension == ".cpp") || (extension == ".cxx") || (extension == ".cc");
    }

    // Every file a fixture's expectations may be written in.
    //
    // The fixture itself; a companion header of the same stem, which is how the corpus
    // names the pair; and any corpus file the run reported a finding in, which catches
    // the shared include-guard helpers that belong to no single fixture. Files outside
    // the corpus tree are left out — a finding in one would be a defect in the runner's
    // setup rather than something a marker should paper over.
    std::vector<fs::path> expectation_files(const fs::path&           fixture,
                                            const mind_the_ast::Violations& violations)
    {
        std::vector<fs::path> files;

        files.push_back(fixture);

        for (const char* suffix : { ".h", ".hpp" })
        {
            const fs::path companion = fs::path(fixture).replace_extension(suffix);
            if (fs::exists(companion))
            {
                files.push_back(companion);
            }
        }

        const fs::path directory = fixture.parent_path();

        for (const mind_the_ast::Violation& violation : violations)
        {
            // Asking whether the file exists beside the fixture, rather than comparing
            // parent paths — the fixture may have been named relatively and a finding
            // never is.
            const fs::path beside = directory / fs::path(violation.file).filename();

            if (fs::exists(beside))
            {
                files.push_back(beside);
            }
        }

        return files;
    }

    std::vector<std::string> compiler_args_for(const fs::path& file)
    {
        const std::string requested = parse_standard(file);

        if (!requested.empty())
        {
            return { "-std=" + requested };
        }

        if (is_cpp_fixture(file))
        {
            return { "-std=c++17" };
        }
        return { "-std=c11" };
    }

    std::vector<Expected> parse_expectations(const fs::path& file)
    {
        std::vector<Expected> expected;
        std::ifstream         stream(file);
        std::string           line;
        uint32_t              number = 0U;

        while (std::getline(stream, line))
        {
            ++number;
            const std::size_t marker = line.find("//@");
            if (marker == std::string::npos)
            {
                continue;
            }
            std::istringstream tokens(line.substr(marker + 3U));
            std::string        token;
            while (tokens >> token)
            {
                if (is_rule_id(token))
                {
                    expected.emplace_back(number, token);
                }
            }
        }
        return expected;
    }

    // A produced violation must always carry catalog-derived metadata. An empty
    // standard_ref or category means a detector reported a rule ID that the
    // catalog does not define (e.g. an implemented-but-uncatalogued rule):
    // the stored violation still matches an '//@ R###' marker, so the ordinary
    // (line, rule_id) comparison would pass while the report ships blank fields.
    // Returns a description of the first such defect, or empty if metadata is sound.
    std::string metadata_defect(const mind_the_ast::Violations& violations)
    {
        for (const mind_the_ast::Violation& v : violations)
        {
            if (v.standard_ref.empty() || v.category.empty())
            {
                return v.rule_id + "@" + std::to_string(v.line) + " has empty " +
                       (v.standard_ref.empty() ? "standard_ref" : "category") +
                       " (rule id not in the catalog?)";
            }
        }
        return std::string();
    }

    void print_set(const std::vector<Expected>& items)
    {
        for (const Expected& item : items)
        {
            std::cout << " " << item.second << "@" << item.first;
        }
        if (items.empty())
        {
            std::cout << " (none)";
        }
    }

    // A whole-program ("system") case spans several files, so its expectations and
    // findings are keyed by (file basename, line, rule_id) — a bare line number is
    // ambiguous once more than one file is involved.
    using SysExpected = std::tuple<std::string, uint32_t, std::string>;

    bool is_under_system(const fs::path& path)
    {
        for (const fs::path& part : path)
        {
            if (part == "system")
            {
                return true;
            }
        }
        return false;
    }

    void print_sys_set(const std::vector<SysExpected>& items)
    {
        for (const SysExpected& item : items)
        {
            std::cout << " " << std::get<2>(item) << "@" << std::get<0>(item) << ":"
                      << std::get<1>(item);
        }
        if (items.empty())
        {
            std::cout << " (none)";
        }
    }
} // namespace

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cerr << "usage: mind_the_ast_tests <file-or-dir> ...\n";
        return 2;
    }

    std::vector<fs::path> files;
    std::vector<fs::path> system_groups; // each subdir of a 'system/' folder is one program
    for (int i = 1; i < argc; ++i)
    {
        const fs::path path = argv[i];
        if (fs::is_directory(path) && path.filename() == "system")
        {
            // The 'system' folder itself: every subdirectory is one program.
            for (const fs::directory_entry& entry : fs::directory_iterator(path))
            {
                if (entry.is_directory())
                {
                    system_groups.push_back(entry.path());
                }
            }
        }
        else if (fs::is_directory(path) && is_under_system(path))
        {
            // A single whole-program case, named directly (as CTest does).
            system_groups.push_back(path);
        }
        else if (fs::is_directory(path))
        {
            for (const fs::directory_entry& entry : fs::recursive_directory_iterator(path))
            {
                if (entry.is_regular_file() && !is_under_system(entry.path()) &&
                    ((entry.path().extension() == ".c") || is_cpp_fixture(entry.path())))
                {
                    files.push_back(entry.path());
                }
            }

            const fs::path system_root = path / "system";
            if (fs::is_directory(system_root))
            {
                for (const fs::directory_entry& entry : fs::directory_iterator(system_root))
                {
                    if (entry.is_directory())
                    {
                        system_groups.push_back(entry.path());
                    }
                }
            }
        }
        else
        {
            files.push_back(path);
        }
    }
    std::sort(files.begin(), files.end());
    std::sort(system_groups.begin(), system_groups.end());

    mind_the_ast::Catalog catalog;
    if (!catalog.load_from_file(mind_the_ast::default_catalog_path()))
    {
        std::cerr << "error: the rule catalog (rules.json) could not be loaded.\n";
        return 3;
    }

    // The C++ half of the catalog. Required here, unlike at run time, where its
    // absence is a C-only entitlement: a .cpp fixture's findings would otherwise
    // carry no metadata and the metadata check below would report the fixture as
    // broken rather than the catalog as missing.
    if (!catalog.append_from_file(mind_the_ast::default_cpp_catalog_path()))
    {
        std::cerr << "error: the C++ rule catalog (rules_cpp.json) could not be loaded.\n";
        return 3;
    }

    uint32_t passed = 0U;
    uint32_t failed = 0U;

    for (const fs::path& file : files)
    {
        const mind_the_ast::Violations violations = mind_the_ast::analyze_source_file(
            file.string(), compiler_args_for(file), catalog, parse_boolean_type(file));

        // A fixture is no longer only its own file. Reporting scope is every file the
        // project owns, so a finding can land in a header the fixture includes — and a
        // marker has to be able to live there. Expectations are read from the fixture,
        // from a companion header of the same stem (the corpus convention), and from
        // any other corpus file the run actually reported in, which is what reaches the
        // few shared helpers like guarded.h that no single fixture is named after.
        //
        // The comparison is by file *and* line for the same reason the system-group
        // runner has always compared that way: two files can have a finding on line 20.
        std::vector<SysExpected> expected;
        std::set<std::string>    sources_read;

        for (const fs::path& companion : expectation_files(file, violations))
        {
            // By filename, because the same file arrives spelled two ways: as the path
            // the runner was invoked with, and as the absolute path a finding carries.
            if (!sources_read.insert(companion.filename().string()).second)
            {
                continue;
            }

            for (const Expected& marker : parse_expectations(companion))
            {
                expected.emplace_back(companion.filename().string(), marker.first,
                                      marker.second);
            }
        }

        std::vector<SysExpected> got;
        for (const mind_the_ast::Violation& v : violations)
        {
            got.emplace_back(fs::path(v.file).filename().string(), v.line, v.rule_id);
        }
        std::sort(expected.begin(), expected.end());
        std::sort(got.begin(), got.end());

        const std::string bad_metadata = metadata_defect(violations);

        if (expected == got && bad_metadata.empty())
        {
            ++passed;
            std::cout << "PASS " << file.filename().string() << " (" << got.size()
                      << " violation(s))\n";
        }
        else
        {
            ++failed;
            std::cout << "FAIL " << file.filename().string() << "\n";
            if (expected != got)
            {
                std::cout << "  expected:";
                print_sys_set(expected);
                std::cout << "\n  actual:  ";
                print_sys_set(got);
                std::cout << "\n";
            }
            if (!bad_metadata.empty())
            {
                std::cout << "  metadata defect: " << bad_metadata << "\n";
            }
        }
    }

    // Whole-program cases: every source in the group directory is one program,
    // analysed together, with '//@ R###' markers spread across the files.
    //
    // A group is one language, and its extension picks it exactly as a single-file
    // fixture's does — the whole group is compiled with one standard, so a group
    // mixing .c and .cpp would be compiling half of it wrongly. That is also why the
    // C++ System rules could not be tested by ordinary fixtures: an ordinary fixture
    // never reaches the whole-program phase at all.
    for (const fs::path& group : system_groups)
    {
        std::vector<fs::path>    group_files;
        std::vector<std::string> sources;
        bool                     cpp_group = false;
        // Recursive, because a group's header may sit in a subdirectory — which is the
        // whole point of c_header_two_spellings, where one header is reached by two
        // different paths. Now that a finding can land in a header, its markers have to
        // be found there.
        for (const fs::directory_entry& entry : fs::recursive_directory_iterator(group))
        {
            if (!entry.is_regular_file())
            {
                continue;
            }
            group_files.push_back(entry.path());
            if (entry.path().extension() == ".c")
            {
                sources.push_back(entry.path().string());
            }
            else if (is_cpp_fixture(entry.path()))
            {
                sources.push_back(entry.path().string());
                cpp_group = true;
            }
        }
        std::sort(group_files.begin(), group_files.end());
        std::sort(sources.begin(), sources.end());

        std::string group_standard;
        for (const fs::path& file : group_files)
        {
            group_standard = parse_standard(file);
            if (!group_standard.empty())
            {
                break;
            }
        }

        if (group_standard.empty())
        {
            group_standard = cpp_group ? "c++17" : "c11";
        }

        bool header_macros = false;
        for (const fs::path& file : group_files)
        {
            header_macros = header_macros || asks_unused_header_macros(file);
        }

        const mind_the_ast::Violations violations = mind_the_ast::analyze_source_files(
            sources, std::vector<std::string>{ "-std=" + group_standard }, catalog,
            header_macros);

        std::vector<SysExpected> expected;
        for (const fs::path& file : group_files)
        {
            const std::string base = file.filename().string();
            for (const Expected& marker : parse_expectations(file))
            {
                expected.emplace_back(base, marker.first, marker.second);
            }
        }
        std::vector<SysExpected> got;
        for (const mind_the_ast::Violation& v : violations)
        {
            got.emplace_back(fs::path(v.file).filename().string(), v.line, v.rule_id);
        }
        std::sort(expected.begin(), expected.end());
        std::sort(got.begin(), got.end());

        const std::string bad_metadata = metadata_defect(violations);

        if (expected == got && bad_metadata.empty())
        {
            ++passed;
            std::cout << "PASS [system] " << group.filename().string() << " (" << got.size()
                      << " violation(s))\n";
        }
        else
        {
            ++failed;
            std::cout << "FAIL [system] " << group.filename().string() << "\n";
            if (expected != got)
            {
                std::cout << "  expected:";
                print_sys_set(expected);
                std::cout << "\n  actual:  ";
                print_sys_set(got);
                std::cout << "\n";
            }
            if (!bad_metadata.empty())
            {
                std::cout << "  metadata defect: " << bad_metadata << "\n";
            }
        }
    }

    std::cout << "\n" << passed << " passed, " << failed << " failed.\n";
    return failed == 0U ? 0 : 1;
}
