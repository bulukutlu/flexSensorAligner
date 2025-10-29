#include "SteppingAction.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"

SteppingAction::SteppingAction(DetectorConstruction* det, EventAction* event)
    : G4UserSteppingAction(), fDetector(det), fEventAction(event) {}

SteppingAction::~SteppingAction() {}

void SteppingAction::UserSteppingAction(const G4Step* aStep) {
    // This method is for more complex logic.
    // For this simplified case, the SensitiveDetector handles the hit recording.
    // We don't need to do anything here.
}
