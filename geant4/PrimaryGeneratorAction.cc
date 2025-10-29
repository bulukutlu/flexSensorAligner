#include "PrimaryGeneratorAction.hh"
#include "G4Event.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include <cmath>

PrimaryGeneratorAction::PrimaryGeneratorAction(DetectorConstruction* det)
    : G4VUserPrimaryGeneratorAction(), fDetectorConstruction(det) {
    
    fParticleGun = new G4ParticleGun(1); // 1 particle per event
    
    // Default beam configuration
    SetBeamParticle("proton");
    SetBeamEnergy(1.0 * GeV);
    // Random position in a 1cm x 1cm square at z = -90 cm
    G4double xPos = (G4UniformRand() - 0.5) * 1 * cm;
    G4double yPos = (G4UniformRand() - 0.5) * 1 * cm;
    fParticleGun->SetParticlePosition(G4ThreeVector(xPos, yPos, -90 * cm));
    // Random direction within a small cone around +z
    G4double theta = 0.1 * deg;  // half-angle of the cone
    G4double phi = G4UniformRand() * 360.0 * deg;
    G4double dx = std::sin(theta) * std::cos(phi);
    G4double dy = std::sin(theta) * std::sin(phi);
    G4double dz = std::cos(theta);
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(dx, dy, dz));
    // Alternatively, for a beam strictly along +z:
    // fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));
}

PrimaryGeneratorAction::~PrimaryGeneratorAction() {
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent) {
    fParticleGun->GeneratePrimaryVertex(anEvent);
}

void PrimaryGeneratorAction::SetBeamParticle(const G4String& particleName) {
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle = particleTable->FindParticle(particleName);
    if (particle) {
        fParticleGun->SetParticleDefinition(particle);
    } else {
        G4cout << "Warning: Particle " << particleName << " not found. Using proton." << G4endl;
        fParticleGun->SetParticleDefinition(particleTable->FindParticle("proton"));
    }
}

void PrimaryGeneratorAction::SetBeamEnergy(G4double energy) {
    fParticleGun->SetParticleEnergy(energy);
}
