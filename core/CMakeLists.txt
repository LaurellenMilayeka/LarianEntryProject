add_library(core
    src/dummy.cpp
        include/Entity.h
        src/EntityPool.cpp
        src/EntityPool.h
)
add_library(lep::core ALIAS core)

target_compile_options(core PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror>
)

target_include_directories(core PUBLIC include)
lep_enable_clang_tidy(core)
#lep_set_warnings(core) # CompilerWarning.cmake
lep_enable_sanitizers(core)
lep_enable_coverage(core)