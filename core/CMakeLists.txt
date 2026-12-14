add_library(core
    src/dummy.cpp
)
add_library(lep::core ALIAS core)

target_include_directories(core PUBLIC include)
#lep_set_warnings(core) # CompilerWarning.cmake
#lep_enable_sanitizers(core) # Sanitizers.cmake