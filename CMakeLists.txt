project(sdr-json CXX)
add_subdirectory(extern/sdr-parser)
add_subdirectory(extern/sdr-ifaces)

add_executable(rtlsdr-json src/rtlsdr-json.cpp
              include/rtlsdr-json/rtlsdr-json.h)
target_link_libraries(rtlsdr-json Parser rtlsdr_control)
target_include_directories(rtlsdr-json PUBLIC extern/sdr-parser/include/parser
extern/sdr-ifaces/rtlsdr_control/include/rtlsdr_control)


