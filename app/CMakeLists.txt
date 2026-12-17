add_executable(app
    src/main.cpp
)

target_compile_options(app PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /WX>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic -Werror>
)

target_link_libraries(app PRIVATE lep::sim)
#lep_set_warnings(app)
lep_enable_clang_tidy(app)
lep_enable_sanitizers(app)

if(WIN32)
    set_target_properties(app PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)
endif()