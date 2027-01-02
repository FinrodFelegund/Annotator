add_library(model INTERFACE)

add_subdirectory(annotation)
add_subdirectory(image)

target_link_libraries(model
    INTERFACE
        annotation
        image    
)