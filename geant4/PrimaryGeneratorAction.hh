#ifndef PrimaryGeneratorAction_hh
#define PrimaryGeneratorAction_hh

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "globals.hh"
#include "DetectorConstruction.hh"

class G4Event;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {
public:
    PrimaryGeneratorAction(DetectorConstruction* det);
    virtual ~PrimaryGeneratorAction();

    virtual void GeneratePrimaries(G4Event* anEvent);
    
    // Setters for configurable parameters
    void SetBeamParticle(const G4String& particleName);
    void SetBeamEnergy(G4double energy);
    
private:
    G4ParticleGun* fParticleGun;
    DetectorConstruction* fDetectorConstruction;
};

#endif
