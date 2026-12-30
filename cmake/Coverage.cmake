# Code coverage with GCC's gcov instrumentation, read by gcovr in CI.
# GCC on Linux only: clang writes LLVM-flavoured coverage data and MSVC none,
# and gcovr reads the GCC format. Elsewhere the option is ignored with a warning.
option(ENABLE_COVERAGE "Build with gcov coverage instrumentation (GCC on Linux only)" OFF)

set(LEP_COVERAGE_ACTIVE OFF)
if (ENABLE_COVERAGE)
    if (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(LEP_COVERAGE_ACTIVE ON)
    else()
        message(WARNING "ENABLE_COVERAGE needs GCC on Linux "
                        "(got ${CMAKE_CXX_COMPILER_ID} on ${CMAKE_SYSTEM_NAME}); coverage is off.")
    endif()
endif()

# Applied per target, so only our own code (not Catch2) is instrumented. Every
# library whose lines should appear in the report needs it, not just the tests.
function(lep_enable_coverage target)
    if (NOT LEP_COVERAGE_ACTIVE)
        return()
    endif()

    # -O0 keeps line counts faithful to the source (it comes after the build
    # type's -O2/-O3, so it wins). --coverage at link time pulls in libgcov.
    target_compile_options(${target} PRIVATE --coverage -O0 -g)
    target_link_options(${target} PRIVATE --coverage)
endfunction()
