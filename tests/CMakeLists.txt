# Each test file becomes its own small executable, registered with CTest.
# A test passes when its program returns 0 and fails otherwise.
function(aegis_add_test name)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE aegis_core)
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME ${name} COMMAND ${name})
endfunction()

aegis_add_test(test_version)
aegis_add_test(test_vec2)
aegis_add_test(test_angle)
aegis_add_test(test_pose2d)
