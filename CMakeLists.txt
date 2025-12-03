cmake_minimum_required(VERSION 3.16)
project(PosGuiApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt's automoc/uic/rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find Qt6 with all needed components
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql PrintSupport)

# Sources (.cpp only)
set(SOURCES
    main.cpp
    MainWindow.cpp
    ReceiptDialog.cpp
    LoginDialog.cpp
    ReportDialog.cpp
    MenuMgmtDialog.cpp
)

# Headers (for clarity, moc will pick these up automatically)
set(HEADERS
    MainWindow.h
    ReceiptDialog.h
    LoginDialog.h
    ReportDialog.h
    MenuMgmtDialog.h
)

# Use qt_add_executable (this handles moc automatically)
qt_add_executable(PosGuiApp
    MANUAL_FINALIZATION
    ${SOURCES}
    ${HEADERS}
)

# Link against required Qt modules
target_link_libraries(PosGuiApp PRIVATE
    Qt6::Widgets
    Qt6::Sql
    Qt6::PrintSupport
)

# macOS bundle settings (optional)
set_target_properties(PosGuiApp PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.madrice.pos"
    MACOSX_BUNDLE_BUNDLE_NAME "MadRice POS"
)

install(TARGETS PosGuiApp
        BUNDLE DESTINATION .
        RUNTIME DESTINATION .)

qt_finalize_executable(PosGuiApp)
