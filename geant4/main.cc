#include "G4RunManager.hh"
#include "G4UIExecutive.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"
#include "FTFP_BERT.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "EventAction.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"

int main(int argc, char** argv) {
    // Detect interactive mode (if no arguments) and define UI session
    G4UIExecutive* ui = nullptr;
    if (argc == 1) {
        ui = new G4UIExecutive(argc, argv);
    }

    // Use G4RunManager for a single-threaded application
    auto runManager = new G4RunManager();

    // Set mandatory initialization classes
    auto detectorConstruction = new DetectorConstruction();
    runManager->SetUserInitialization(detectorConstruction);
    
    // Choose the physics list for the simulation
    auto physicsList = new FTFP_BERT;
    runManager->SetUserInitialization(physicsList);

    // Set user action classes
    auto primaryGenerator = new PrimaryGeneratorAction(detectorConstruction);
    runManager->SetUserAction(primaryGenerator);
    
    auto runAction = new RunAction();
    runManager->SetUserAction(runAction);
    
    auto eventAction = new EventAction(runAction);
    runManager->SetUserAction(eventAction);
    
    auto steppingAction = new SteppingAction(detectorConstruction, eventAction);
    runManager->SetUserAction(steppingAction);

    // NOTE: Do NOT initialize here - let macro commands configure geometry first
    // Initialization will happen automatically on first /run/beamOn command

    // Initialize visualization
    auto visManager = new G4VisExecutive();
    visManager->Initialize();

    // Get the pointer to the User Interface manager
    auto UImanager = G4UImanager::GetUIpointer();

    if (ui) {
        // Interactive mode
        UImanager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        delete ui;
    } else {
        // Batch mode, read a macro file
        G4String command = "/control/execute ";
        G4String fileName = argv[1];
        UImanager->ApplyCommand(command + fileName);
    }

    // Job termination
    delete visManager;
    delete runManager;
    return 0;
}
