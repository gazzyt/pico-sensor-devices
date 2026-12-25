if (NOT TARGET sensor_SHT31)
    add_library(sensor_SHT31 INTERFACE)
    
    target_sources(sensor_SHT31 INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/SHT31.cpp
    )
    
    target_include_directories(sensor_SHT31 INTERFACE 
        ${CMAKE_CURRENT_LIST_DIR}/include
    )

    target_link_libraries(sensor_SHT31 INTERFACE sensor_Wire)
endif()
