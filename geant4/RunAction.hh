#ifndef RunAction_hh
#define RunAction_hh

#include "G4UserRunAction.hh"
#include "globals.hh"
#include <fstream>
#include <vector>

class G4Run;

class RunAction : public G4UserRunAction {
public:
    RunAction();
    virtual ~RunAction();

    virtual void BeginOfRunAction(const G4Run* run);
    virtual void EndOfRunAction(const G4Run* run);
    
    // Method to add hit data from an event
    void AddHit(G4int layer, G4double x, G4double y, G4double z);
    
    // Get the output file stream for writing hits
    std::ofstream& GetOutputStream() { return fOutput; }

private:
    std::ofstream fOutput;
    std::vector<G4double> fHitsX, fHitsY, fHitsZ;
    std::vector<G4int> fLayers;
};

#endif
