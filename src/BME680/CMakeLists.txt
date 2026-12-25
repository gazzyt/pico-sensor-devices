if (NOT TARGET sensor_BME680)
    add_library(sensor_BME680 INTERFACE)
    
    target_sources(sensor_BME680 INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/BME680.cpp
        ${CMAKE_CURRENT_LIST_DIR}/boschsensortech/bme68x.c
    )
    
    target_include_directories(sensor_BME680 INTERFACE 
        ${CMAKE_CURRENT_LIST_DIR}/include
        ${CMAKE_CURRENT_LIST_DIR}/boschsensortech)

    target_link_libraries(sensor_BME680 INTERFACE sensor_Wire hardware_timer)
endif()
