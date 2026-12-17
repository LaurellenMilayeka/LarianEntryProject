# Runs clang-tidy (configured by the root .clang-tidy) on every compile of a target.
# Diagnostics listed in WarningsAsErrors make the build fail.
option(LEP_CLANG_TIDY "Run clang-tidy during the build" ON)

if (LEP_CLANG_TIDY)
    find_program(LEP_CLANG_TIDY_EXE NAMES clang-tidy)
    if (NOT LEP_CLANG_TIDY_EXE)
        message(WARNING "LEP_CLANG_TIDY is ON but clang-tidy was not found; skipping.")
    endif()
endif()

# Applied per target, so third-party code (Catch2, etc.) is never checked.
function(lep_enable_clang_tidy target)
    if (LEP_CLANG_TIDY AND LEP_CLANG_TIDY_EXE)
        set_target_properties(${target} PROPERTIES
            CXX_CLANG_TIDY "${LEP_CLANG_TIDY_EXE};--quiet")
    endif()
endfunction()
