cmake_minimum_required(VERSION 3.24)

project(HotlineConnect VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 components
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Network
    Multimedia
)

# Find libQuotient for Matrix protocol support
find_package(PkgConfig REQUIRED)
pkg_check_modules(Quotient REQUIRED IMPORTED_TARGET QuotientQt6)


# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Source files
set(SOURCES
    src/main.cpp
    src/core/application.cpp
    src/core/settings.cpp
    src/core/matrix_client.cpp
    src/core/demo_data.cpp
    src/models/room_model.cpp
    src/models/message_model.cpp
    src/models/user_model.cpp
    src/views/main_window.cpp
    src/views/login_dialog.cpp
    src/views/room_list_widget.cpp
    src/views/chat_view_widget.cpp
    src/views/member_list_widget.cpp
    src/views/create_room_dialog.cpp
    src/views/join_room_dialog.cpp
    src/controllers/chat_controller.cpp
)

# Header files
set(HEADERS
    include/core/application.h
    include/core/settings.h
    include/core/matrix_client.h
    include/core/demo_data.h
    include/models/room_model.h
    include/models/message_model.h
    include/models/user_model.h
    include/views/main_window.h
    include/views/login_dialog.h
    include/views/room_list_widget.h
    include/views/chat_view_widget.h
    include/views/member_list_widget.h
    include/views/create_room_dialog.h
    include/views/join_room_dialog.h
    include/controllers/chat_controller.h
)

# UI files (currently not using Qt Designer)
# set(UI_FILES
#     ui/main_window.ui
#     ui/login_dialog.ui
# )

# Resource files
set(RESOURCES
    resources/resources.qrc
)

# Create executable
add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${RESOURCES}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Multimedia
    QuotientQt6
)

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Install target
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# Enable warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)
endif()
