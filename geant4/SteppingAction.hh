#ifndef SteppingAction_hh
#define SteppingAction_hh

#include "G4UserSteppingAction.hh"
#include "globals.hh"
#include "DetectorConstruction.hh"
#include "EventAction.hh"

class G4Step;

class SteppingAction : public G4UserSteppingAction {
public:
    SteppingAction(DetectorConstruction* det, EventAction* event);
    virtual ~SteppingAction();

    virtual void UserSteppingAction(const G4Step* step);
    
private:
    DetectorConstruction* fDetector;
    EventAction* fEventAction;
};

#endif
