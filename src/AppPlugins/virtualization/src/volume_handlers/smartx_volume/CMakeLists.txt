file(GLOB_RECURSE smartxvol_srcs *.cpp)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/zadp/include    
)
add_library(smartx_volume_obj
    OBJECT
    ${smartxvol_srcs})

target_link_libraries(smartx_volume_obj
    PRIVATE
    vir_safe_cmplib

    PUBLIC
    zbs
)

target_link_directories(smartx_volume_obj
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/zadp/lib64
)
MESSAGE("*****CMAKE_CURRENT_SOURCE_DIR*****: ${CMAKE_CURRENT_SOURCE_DIR}")
