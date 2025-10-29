#ifndef EventAction_hh
#define EventAction_hh

#include "G4UserEventAction.hh"
#include "globals.hh"
#include "RunAction.hh"

class G4Event;

class EventAction : public G4UserEventAction {
public:
    EventAction(RunAction* runAction);
    virtual ~EventAction();

    virtual void BeginOfEventAction(const G4Event* event);
    virtual void EndOfEventAction(const G4Event* event);
    
    // Method to store information about the hits in the current event
    void SetHitInformation(G4int layer, G4double x, G4double y, G4double z);
    
    // Getters for hit information
    G4int GetLayerHit() const { return fLayerHit; }
    G4double GetXHit() const { return fXHit; }
    G4double GetYHit() const { return fYHit; }
    G4double GetZHit() const { return fZHit; }

private:
    RunAction* fRunAction;
    G4int fLayerHit;
    G4double fXHit, fYHit, fZHit;
};

#endif
