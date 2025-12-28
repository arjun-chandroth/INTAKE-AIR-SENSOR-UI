idf_component_register(
    SRCS 
        "DFRobot_AirQualitySensor.cpp"
        "pm25_wrapper.cpp"
    INCLUDE_DIRS "."
    REQUIRES 
        driver
        cxx
)
