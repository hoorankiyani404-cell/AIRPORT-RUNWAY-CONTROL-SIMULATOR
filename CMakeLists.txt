cmake_minimum_required(VERSION 3.16)
project(AeroControl LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(AirportBackend STATIC
    AddFlight.cpp
    AssignRunway.cpp
    CancelWaitingFlight.cpp
    CompleteFlight.cpp
    DisplayRunwayStatus.cpp
    FindWaitingFlight.cpp
    FlightHistory.cpp
    FlightList.cpp
    FlightQueue.cpp
    HandleEmergency.cpp
    OperationStack.cpp
    PriorityQueue.cpp
    RecentOperations.cpp
    RemoveWaitingFlight.cpp
    RequestLanding.cpp
    RequestTakeoff.cpp
    RunwayList.cpp
    SearchFlight.cpp
    Airport.h
    Flight.h
    FlightHistory.h
    FlightList.h
    FlightQueue.h
    OperationStack.h
    PriorityQueue.h
    RunwayList.h
)
option(BUILD_GUI "Build Qt Widgets simulator" ON)
if(BUILD_GUI)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
    add_executable(AeroControl main.cpp)
    target_link_libraries(AeroControl PRIVATE AirportBackend Qt${QT_VERSION_MAJOR}::Widgets)
endif()
enable_testing()
add_executable(BackendTest backend_test.cpp)
target_link_libraries(BackendTest PRIVATE AirportBackend)
add_test(NAME AirportBackendTest COMMAND BackendTest)
