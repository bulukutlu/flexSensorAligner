#include "SensitiveDetector.hh"
#include "RunAction.hh"
#include "G4Step.hh"
#include "G4HCofThisEvent.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include <fstream>
#include <string>

SensitiveDetector::SensitiveDetector(const G4String& name)
    : G4VSensitiveDetector(name) {}

SensitiveDetector::~SensitiveDetector() {}

void SensitiveDetector::Initialize(G4HCofThisEvent* hce) {}

G4bool SensitiveDetector::ProcessHits(G4Step* aStep, G4TouchableHistory*) {
    // The sensitive detector is only attached to active layers
    // Record particle crossing when entering the volume (boundary crossing)
    G4StepPoint* preStepPoint = aStep->GetPreStepPoint();
    
    if (preStepPoint->GetStepStatus() == fGeomBoundary) {
        G4ThreeVector pos = preStepPoint->GetPosition();
        G4int layerIndex = preStepPoint->GetTouchableHandle()->GetCopyNumber();
        G4int eventID = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
        G4int trackID = aStep->GetTrack()->GetTrackID();

        // Get output file from RunAction
        const G4UserRunAction* runAction = G4RunManager::GetRunManager()->GetUserRunAction();
        RunAction* myRunAction = const_cast<RunAction*>(dynamic_cast<const RunAction*>(runAction));
        
        if (myRunAction) {
            std::ofstream& output = myRunAction->GetOutputStream();
            if (output.is_open()) {
                output << eventID << "," << trackID << "," << layerIndex << ","
                       << pos.x() / mm << "," << pos.y() / mm << "," << pos.z() / mm << G4endl;
            }
        }
    }
    
    return true;
}

void SensitiveDetector::EndOfEvent(G4HCofThisEvent*) {}
