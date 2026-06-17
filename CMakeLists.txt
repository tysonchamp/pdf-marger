cmake_minimum_required(VERSION 3.10)
project(pdf_merger)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Try to find qpdf package (standard for vcpkg / macOS)
find_package(qpdf QUIET)

if(qpdf_FOUND)
    add_executable(pdf_merger pdf_merger.cpp)
    if(TARGET qpdf::qpdf)
        target_link_libraries(pdf_merger PRIVATE qpdf::qpdf)
    elseif(TARGET qpdf::libqpdf)
        target_link_libraries(pdf_merger PRIVATE qpdf::libqpdf)
    else()
        target_link_libraries(pdf_merger PRIVATE qpdf)
    endif()
else()
    # Fallback to pkg-config for Linux systems
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(QPDF REQUIRED libqpdf)
    
    add_executable(pdf_merger pdf_merger.cpp)
    target_include_directories(pdf_merger PRIVATE ${QPDF_INCLUDE_DIRS})
    target_link_directories(pdf_merger PRIVATE ${QPDF_LIBRARY_DIRS})
    target_link_libraries(pdf_merger PRIVATE ${QPDF_LIBRARIES})
endif()
