# [wcw] One-definition-rule guard for recompui's .cpp files (cmake -DSOURCE_DIR=<recompui/src> -P this file).
#
# A struct or class written straight inside a named namespace (four spaces in, the recompui style) has external
# linkage even when the file only uses it locally. If two files each define their own type of the same name that way,
# the program breaks the one-definition rule without any compiler or linker error: the linker keeps one copy of each
# template member (std::vector<T>::push_back and so on) and both files run it. That crashed the Conversions dialog
# in 0.3.0/0.3.1: it ran the Model packs dialog's push_back for its own, smaller RowWidgets (WWFNoMercyRecomp#24,
# WWFWrestleMania2000Recomp#10).
#
# File-local types go in an anonymous namespace (eight spaces in, so this check skips them). This fails the build
# when two .cpp files define a type of the same name at namespace level. It reads struct, class, union and enum
# definitions (templates too) written four spaces in with the { on the same line; other layouts aren't seen.
if (NOT SOURCE_DIR)
    message(FATAL_ERROR "check_file_local_types: SOURCE_DIR is not set")
endif()

set(type_regex "^    (template *<[^>]*> *)?(struct|class|union|enum class|enum struct|enum) ([A-Za-z_][A-Za-z0-9_]*)")
file(GLOB_RECURSE sources "${SOURCE_DIR}/*.cpp")
foreach (source IN LISTS sources)
    file(STRINGS "${source}" lines REGEX "${type_regex}[^;]*{")
    foreach (line IN LISTS lines)
        string(REGEX REPLACE "${type_regex}.*" "\\3" name "${line}")
        file(RELATIVE_PATH relative "${SOURCE_DIR}" "${source}")
        if (DEFINED "seen_${name}" AND NOT "${seen_${name}}" STREQUAL "${relative}")
            list(APPEND clashes "${name}: ${seen_${name}} and ${relative}")
        else()
            set("seen_${name}" "${relative}")
        endif()
    endforeach()
endforeach()

if (clashes)
    list(JOIN clashes "\n  " clash_text)
    message(FATAL_ERROR "check_file_local_types: these types are defined at namespace level in more than one .cpp file "
        "(a one-definition-rule break; put file-local types in an anonymous namespace). The check takes a definition "
        "written four spaces in as namespace level:\n  ${clash_text}")
endif()
message(STATUS "check_file_local_types: no namespace-level type defined in two recompui .cpp files")
