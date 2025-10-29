#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "RunAction.hh"

ActionInitialization::ActionInitialization(DetectorConstruction* det)
    : fDetectorConstruction(det) {}

void ActionInitialization::Build() const {
    auto runAction = new RunAction();
    SetUserAction(runAction);
    
    SetUserAction(new PrimaryGeneratorAction(fDetectorConstruction));
    
    auto eventAction = new EventAction(runAction);
    SetUserAction(eventAction);
    
    SetUserAction(new SteppingAction(fDetectorConstruction, eventAction));
}
