add_library(sim
    src/dummy.cpp
)
add_library(lep::sim ALIAS sim)
target_compile_options(sim PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror>
)
target_include_directories(sim PUBLIC include)
target_link_libraries(sim PUBLIC lep::core)
lep_enable_clang_tidy(sim)
#lep_set_warnings(sim)
lep_enable_sanitizers(sim)
lep_enable_coverage(sim)