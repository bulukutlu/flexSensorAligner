#include "RunAction.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"

RunAction::RunAction() : G4UserRunAction() {}

RunAction::~RunAction() {
    if (fOutput.is_open()) {
        fOutput.close();
    }
}

void RunAction::BeginOfRunAction(const G4Run* run) {
    G4cout << "### Run " << run->GetRunID() << " starting..." << G4endl;
    fOutput.open("crossing_points.csv");
    if (fOutput.is_open()) {
        fOutput << "EventID,TrackID,Layer,x_mm,y_mm,z_mm" << G4endl;
        G4cout << "Output file 'crossing_points.csv' opened successfully" << G4endl;
    } else {
        G4cerr << "ERROR: Could not open output file!" << G4endl;
    }
}

void RunAction::EndOfRunAction(const G4Run* run) {
    G4cout << "### Run " << run->GetRunID() << " ending." << G4endl;
    if (fOutput.is_open()) {
        fOutput.close();
    }
}

void RunAction::AddHit(G4int layer, G4double x, G4double y, G4double z) {
    // This method is intentionally left empty. The SteppingAction will handle the file output directly.
    // This avoids large data storage in memory and simplifies the data flow.
}
