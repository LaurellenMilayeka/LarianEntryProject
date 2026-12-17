add_executable(tests
        core/core_tests.cpp
        core/core_tests.cpp
)

target_link_libraries(tests PRIVATE
        lep::sim            # brings lep::core transitively
        Catch2::Catch2WithMain
)

target_compile_options(tests PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror>
)

lep_enable_sanitizers(tests)

include(Catch)
catch_discover_tests(tests)