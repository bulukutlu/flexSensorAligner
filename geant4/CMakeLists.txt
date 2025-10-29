cmake_minimum_required(VERSION 3.5)
project(ToTSimulation)

find_package(Geant4 REQUIRED ui_all vis_all)
find_package(ROOT REQUIRED)

include(${Geant4_USE_FILE})
include(${ROOT_USE_FILE})

include_directories(${CMAKE_SOURCE_DIR})

add_executable(simulation 
    main.cc 
    DetectorConstruction.cc 
    DetectorConstructionMessenger.cc
    PrimaryGeneratorAction.cc 
    EventAction.cc 
    SteppingAction.cc
    RunAction.cc
    SensitiveDetector.cc
    ActionInitialization.cc
)

target_link_libraries(simulation 
    ${Geant4_LIBRARIES} 
    ${ROOT_LIBRARIES}
)