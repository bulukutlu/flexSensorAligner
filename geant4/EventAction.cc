#include "EventAction.hh"
#include "G4Event.hh"

EventAction::EventAction(RunAction* runAction)
    : G4UserEventAction(), fRunAction(runAction) {}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event* event) {
    // Reset hit information for each new event
    fLayerHit = -1;
    fXHit = fYHit = fZHit = 0.0;
}

void EventAction::EndOfEventAction(const G4Event* event) {
    if (event->GetEventID() % 1000 == 0) {
        G4cout << ">>> End of event: " << event->GetEventID() << G4endl;
    }
}

void EventAction::SetHitInformation(G4int layer, G4double x, G4double y, G4double z) {
    fLayerHit = layer;
    fXHit = x;
    fYHit = y;
    fZHit = z;
}
