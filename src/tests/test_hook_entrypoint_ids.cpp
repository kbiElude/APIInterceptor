/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests that every hook entrypoint reports under the id of the function it hooks: the file of an entrypoint is named after its function, and the
 * names of the functions must say so for the id the file uses. The dumper completes a call by looking for the latest unfinished call of the id it
 * is told: a wrong id never finds one, leaves the call open and makes each later completion walk every call held.
 */
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    constexpr char   D3D8_UTILS_DIRECTORY[]             = "interception/core/D3D8Utils";
    constexpr char   D3D9_UTILS_DIRECTORY[]             = "interception/core/D3D9Utils";
    constexpr char   ENTRYPOINTS_DIRECTORY_NAME[]       = "entrypoints";
    constexpr char   FUNCTION_ID_PATTERN[]              = "APIInterceptor::APIFUNCTION_(\\w+)";
    constexpr char   FUNCTION_NAMES_DIRECTORY[]         = "capture/api_dump_names";
    constexpr char   FUNCTION_NAME_ASSIGNMENT_PATTERN[] = "APIFUNCTION_(\\w+)\\)\\s*\\{\\s*result_ptr\\s*=\\s*\"(\\w+)\"";
    constexpr char   FUNCTION_NAME_ROW_PATTERN[]        = "APIFUNCTION_(\\w+),\\s*\"(\\w+)\"";
    constexpr char   HOOKS_DIRECTORY[]                  = "interception/hooks";
    constexpr size_t MIN_N_ENTRYPOINT_FILES             = 1000;
    constexpr char   SOURCE_EXTENSION[]                 = ".cpp";

    struct Entrypoint
    {
        std::set<std::string> function_id_set;
        std::filesystem::path path;
    };

    void                               add_function_names       (const std::string&                  in_text,
                                                                 const char*                         in_pattern_ptr,
                                                                 std::map<std::string, std::string>* inout_function_name_map_ptr);
    std::vector<Entrypoint>            get_entrypoint_vec       ();
    std::set<std::string>              get_function_id_set      (const std::string&                  in_text);
    std::map<std::string, std::string> get_function_name_map    ();
    bool                               has_entrypoints_directory(const std::filesystem::path&        in_path);
    std::string                        make_comparable_name     (const std::string&                  in_name);
    std::string                        read_text_file           (const std::filesystem::path&        in_path);

    void add_function_names(const std::string&                  in_text,
                            const char*                         in_pattern_ptr,
                            std::map<std::string, std::string>* inout_function_name_map_ptr)
    {
        const auto           begin_iterator = in_text.begin();
        const auto           end_iterator   = in_text.end();
        const std::regex     name_regex    (in_pattern_ptr);
        std::sregex_iterator match_iterator(begin_iterator,
                                            end_iterator,
                                            name_regex);

        const std::sregex_iterator end_of_matches;

        for (; match_iterator != end_of_matches;
             ++match_iterator)
        {
            (*inout_function_name_map_ptr)[(*match_iterator)[1].str()] = (*match_iterator)[2].str();
        }
    }

    std::vector<Entrypoint> get_entrypoint_vec()
    {
        const std::filesystem::path hooks_directory = std::filesystem::path(APIINTERCEPTOR_SRC_DIR) / HOOKS_DIRECTORY;
        std::vector<Entrypoint>     result_vec;

        for (const auto& directory_entry : std::filesystem::recursive_directory_iterator(hooks_directory) )
        {
            if (directory_entry.is_regular_file() )
            {
                const auto path = directory_entry.path();

                if (path.extension() == SOURCE_EXTENSION)
                {
                    if (has_entrypoints_directory(path) )
                    {
                        Entrypoint entrypoint;

                        entrypoint.function_id_set = get_function_id_set(read_text_file(path) );
                        entrypoint.path            = path;

                        if (entrypoint.function_id_set.empty() == false)
                        {
                            result_vec.push_back(entrypoint);
                        }
                    }
                }
            }
        }

        return result_vec;
    }

    std::set<std::string> get_function_id_set(const std::string& in_text)
    {
        const auto            begin_iterator = in_text.begin();
        const auto            end_iterator   = in_text.end();
        const std::regex id_regex(FUNCTION_ID_PATTERN);
        std::set<std::string> result_set;

        std::sregex_iterator match_iterator(begin_iterator,
                                            end_iterator,
                                            id_regex);
        const std::sregex_iterator end_of_matches;

        for (; match_iterator != end_of_matches;
             ++match_iterator)
        {
            result_set.insert( (*match_iterator)[1].str() );
        }

        return result_set;
    }

    /* Most names are in rows of the table of names; the names of the Direct3D 8 and 9 factories are set by hand. */
    std::map<std::string, std::string> get_function_name_map()
    {
        const std::filesystem::path source_root(APIINTERCEPTOR_SRC_DIR);
        const std::filesystem::path        directory_array[] =
        {
            source_root / D3D8_UTILS_DIRECTORY,
            source_root / D3D9_UTILS_DIRECTORY,
            source_root / FUNCTION_NAMES_DIRECTORY
        };
        std::map<std::string, std::string> result_map;

        for (const auto& directory : directory_array)
        {
            for (const auto& directory_entry : std::filesystem::recursive_directory_iterator(directory) )
            {
                if (directory_entry.is_regular_file() )
                {
                    const auto path = directory_entry.path();

                    if (path.extension() == SOURCE_EXTENSION)
                    {
                        const auto text = read_text_file(path);

                        add_function_names(text,
                                           FUNCTION_NAME_ROW_PATTERN,
                                          &result_map);
                        add_function_names(text,
                                           FUNCTION_NAME_ASSIGNMENT_PATTERN,
                                          &result_map);
                    }
                }
            }
        }

        return result_map;
    }

    bool has_entrypoints_directory(const std::filesystem::path& in_path)
    {
        bool result = false;

        for (const auto& component : in_path)
        {
            if (component == ENTRYPOINTS_DIRECTORY_NAME)
            {
                result = true;

                break;
            }
        }

        return result;
    }

    std::string make_comparable_name(const std::string& in_name)
    {
        std::string result;

        for (const char character : in_name)
        {
            if (character != '_')
            {
                result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(character) ) ) );
            }
        }

        return result;
    }

    std::string read_text_file(const std::filesystem::path& in_path)
    {
        std::ifstream file_stream(in_path,
                                  std::ios::binary);
        std::ostringstream text_stream;

        text_stream << file_stream.rdbuf();

        return text_stream.str();
    }
}

TEST(HookEntrypoints, EveryEntrypointNamesExactlyOneFunctionId)
{
    const auto entrypoint_vec = get_entrypoint_vec();

    ASSERT_GE(entrypoint_vec.size(),
              MIN_N_ENTRYPOINT_FILES) << "The entrypoint sources were not found under " << APIINTERCEPTOR_SRC_DIR;

    for (const auto& entrypoint : entrypoint_vec)
    {
        if (entrypoint.function_id_set.size() != 1)
        {
            std::string id_list;

            for (const auto& function_id : entrypoint.function_id_set)
            {
                id_list += " " + function_id;
            }

            ADD_FAILURE() << entrypoint.path.generic_string() << " names " << entrypoint.function_id_set.size() << " function ids:" << id_list;
        }
    }
}

TEST(HookEntrypoints, TheFileNameOfEveryEntrypointIsTheNameOfItsFunction)
{
    const auto entrypoint_vec    = get_entrypoint_vec();
    const auto function_name_map = get_function_name_map();

    ASSERT_FALSE(function_name_map.empty() ) << "The names of the functions were not found under " << APIINTERCEPTOR_SRC_DIR;

    for (const auto& entrypoint : entrypoint_vec)
    {
        if (entrypoint.function_id_set.size() == 1)
        {
            const auto& function_id   = *entrypoint.function_id_set.begin();
            const auto  name_iterator = function_name_map.find(function_id);

            if (name_iterator == function_name_map.end() )
            {
                ADD_FAILURE() << entrypoint.path.generic_string() << " reports as " << function_id << ", which has no name";
            }
            else
            {
                const auto function_name = make_comparable_name(name_iterator->second);
                const auto stem_name     = make_comparable_name(entrypoint.path.stem().string() );

                if (function_name != stem_name)
                {
                    ADD_FAILURE() << entrypoint.path.generic_string() << " reports as " << function_id << ", which is the function " << name_iterator->second;
                }
            }
        }
    }
}
