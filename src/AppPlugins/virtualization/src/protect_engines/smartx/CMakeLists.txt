set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
file(GLOB_RECURSE smartx_srcs *.cpp *.h)
add_library(smartx_engine
        SHARED
        ${smartx_srcs})

target_link_libraries(smartx_engine
    PUBLIC
    vir_safe_cmplib
)