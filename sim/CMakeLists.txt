add_library(sim
    src/dummy.cpp
)
add_library(lep::sim ALIAS sim)
target_include_directories(sim PUBLIC include)
target_link_libraries(sim PUBLIC lep::core)
#lep_set_warnings(sim)
#lep_set_sanitizers(sim)