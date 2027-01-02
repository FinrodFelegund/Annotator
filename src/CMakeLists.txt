add_executable(Annotator main.cpp)

add_subdirectory(controller)
add_subdirectory(model)
add_subdirectory(view)

target_link_libraries(Annotator
    PRIVATE
        controller
        model
        view
        Qt6::Widgets
)