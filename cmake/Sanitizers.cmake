# AddressSanitizer + UndefinedBehaviorSanitizer.
# Flags must be given at both compile and link time.
option(ENABLE_SANITIZERS "Build with -fsanitize=address,undefined" OFF)

function(lep_enable_sanitizers target)
    if (NOT ENABLE_SANITIZERS)
        return()
    endif()

    if (MSVC)
        # MSVC has ASan only (no UBSan).
        target_compile_options(${target} PRIVATE /DEBUG /Zi /fsanitize=address)
    else()
        target_compile_options(${target} PRIVATE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer)   # readable stack traces
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    endif()
endfunction()
