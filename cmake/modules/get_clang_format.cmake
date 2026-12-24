# The SDK submodule ships the .clang-format this project uses. Upstream downloads it from GitHub on
# every configure, which fails the whole build when GitHub answers with an error.
function(get_clang_format)
    set(SDK_FILE ${PROJECT_SOURCE_DIR}/src/MEGASync/mega/.clang-format)
    if(EXISTS ${SDK_FILE})
        message(STATUS "Copying .clang-format from the MEGA SDK")
        file(COPY ${SDK_FILE} DESTINATION ${PROJECT_SOURCE_DIR})
    else()
        message(WARNING "${SDK_FILE} not found. Code formatting will not match the project style.")
    endif()
endfunction()
