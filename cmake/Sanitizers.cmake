# AddressSanitizer + UndefinedBehaviorSanitizer.
# Flags must be given at both compile and link time.
option(ENABLE_SANITIZERS "Build with -fsanitize=address,undefined" OFF)

# MSVC has ASan only (no UBSan), and it must cover every object file in the
# program, third-party code (Catch2) included: with ASan the MSVC STL stamps each
# .obj with its container-annotation setting, and link.exe refuses to mix them
# (LNK2038 'annotate_vector'/'annotate_string', then LNK1319). So it is applied
# to the whole build here, before any dependency is added, instead of per target.
# This file must therefore be included before cmake/Dependencies.cmake.
if (ENABLE_SANITIZERS AND MSVC)
    add_compile_options(/fsanitize=address)

    # Debug info in every configuration, Release included, so ASan reports have
    # symbols. A toolchain or command line that already chose a format keeps it.
    if (NOT DEFINED CMAKE_MSVC_DEBUG_INFORMATION_FORMAT)
        set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT ProgramDatabase)   # /Zi
    endif()

    # /DEBUG is a linker option (it makes link.exe write the .pdb that ASan uses
    # to symbolize reports); given to cl it does nothing. ASan instrumentation
    # cannot be linked incrementally.
    add_link_options(/DEBUG /INCREMENTAL:NO)

    # The instrumented .exe needs the ASan runtime DLL at run time. It ships next
    # to cl.exe, which is only on PATH inside a Visual Studio developer prompt
    # (not in CI), so lep_enable_sanitizers() copies it beside each executable.
    # Under msvc-wine the compiler is a wrapper script and nothing is found here,
    # which does not matter: Wine cannot run MSVC ASan binaries anyway.
    get_filename_component(_lep_cl_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
    find_file(LEP_ASAN_RUNTIME_DLL clang_rt.asan_dynamic-x86_64.dll
              HINTS "${_lep_cl_dir}" NO_DEFAULT_PATH)
endif()

function(lep_enable_sanitizers target)
    if (NOT ENABLE_SANITIZERS)
        return()
    endif()

    if (MSVC)
        # Flags are already applied to the whole build, see above. Only ship the
        # runtime DLL. This must come before catch_discover_tests(), which runs
        # the .exe in a later POST_BUILD step.
        get_target_property(_type ${target} TYPE)
        if (_type STREQUAL "EXECUTABLE" AND LEP_ASAN_RUNTIME_DLL)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${LEP_ASAN_RUNTIME_DLL}" "$<TARGET_FILE_DIR:${target}>"
                VERBATIM)
        endif()
    else()
        target_compile_options(${target} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer)   # readable stack traces
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    endif()
endfunction()
