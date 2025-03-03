# // clang-format off

# Get the directory name
get_filename_component(DIR_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

# Set the executable name
set(EXE_NAME ${DIR_NAME})

# Declare the executable
add_executable(${EXE_NAME} main.cc)

# Add subdirectories
add_subdirectory(lib)

# Link libraries to the executable
target_link_libraries(${EXE_NAME} PRIVATE synthetic_soc_lib)
