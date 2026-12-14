add_executable(app
    src/main.cpp
)
target_link_libraries(app PRIVATE lep::sim glfw3)
#lep_set_warnings(app)

if(WIN32)
    set_target_properties(app PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)
endif()