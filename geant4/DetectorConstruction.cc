#include "DetectorConstruction.hh"
#include "DetectorConstructionMessenger.hh"
#include "SensitiveDetector.hh"
#include "G4SDManager.hh"
#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"

DetectorConstruction::DetectorConstruction()
    : G4VUserDetectorConstruction(), fSiLayerLog(nullptr), fWorldLog(nullptr), 
      fWorldPhys(nullptr), fNumberOfLayers(7), fSensorThickness(50 * um),
      fMessenger(nullptr), fGeometryConstructed(false)
{
    // By default layers are flat (not bent)
    fLayerBentFlags = std::vector<G4bool>(fNumberOfLayers, false);
    // Default bend radii and arc lengths (if a layer is marked bent)
    fLayerBendRadii = std::vector<G4double>(fNumberOfLayers, 50.*mm);
    // Default arc length equals sensor XY size (will be used if not overridden)
    fLayerArcLengths = std::vector<G4double>(fNumberOfLayers, 5.*cm);
    // Default layer positions (in mm, will be converted to Geant4 units)
    fLayerZPositions = {0*mm, 25*mm, 50*mm, 75*mm, 100*mm, 125*mm, 150*mm};
    
    // Default layer thicknesses (all 50 um)
    fLayerThicknesses = {50*um, 50*um, 50*um, 50*um, 50*um, 50*um, 50*um};
    
    // Create messenger for UI commands
    fMessenger = new DetectorConstructionMessenger(this);
}

DetectorConstruction::~DetectorConstruction() {
    delete fMessenger;
}

G4VPhysicalVolume* DetectorConstruction::Construct() {
    if (fGeometryConstructed) {
        return fWorldPhys;
    }
    
    G4NistManager* nistManager = G4NistManager::Instance();

    // World
    G4double worldSizeX = 50 * cm;
    G4double worldSizeY = 50 * cm;
    G4double worldSizeZ = 100 * cm;
    G4Material* worldMaterial = nistManager->FindOrBuildMaterial("G4_AIR");
    
    auto worldS = new G4Box("World", worldSizeX / 2, worldSizeY / 2, worldSizeZ / 2);
    fWorldLog = new G4LogicalVolume(worldS, worldMaterial, "World");
    fWorldPhys = new G4PVPlacement(0, G4ThreeVector(), fWorldLog, "World", 0, false, 0);

    // Create layers with current positions and thicknesses
    CreateLayers();
    
    fGeometryConstructed = true;
    return fWorldPhys;
}

void DetectorConstruction::ConstructSDandField() {
    if (fLayerLogicals.empty()) return;
    
    // Register sensitive detector
    G4SDManager* sdManager = G4SDManager::GetSDMpointer();
    auto siSD = new SensitiveDetector("SiSD");
    sdManager->AddNewDetector(siSD);
    
    // Attach sensitive detector to all layers
    for (auto* logicalVolume : fLayerLogicals) {
        logicalVolume->SetSensitiveDetector(siSD);
    }
}

void DetectorConstruction::CreateLayers() {
    // Clear existing layer placements
    // NOTE: Do NOT manually delete physical volumes - Geant4's geometry manager handles this
    fLayerPhysicals.clear();
    fLayerLogicals.clear();
    
    G4NistManager* nistManager = G4NistManager::Instance();
    G4Material* siMaterial = nistManager->FindOrBuildMaterial("G4_Si");
    G4double sensorSizeXY = 5 * cm;
    
    // Ensure we have thickness values for all layers
    while (fLayerThicknesses.size() < fLayerZPositions.size()) {
        fLayerThicknesses.push_back(fSensorThickness); // Use default if not specified
    }
    
    // Create individual layers at specified Z positions with individual thicknesses
    for (size_t i = 0; i < fLayerZPositions.size() && i < static_cast<size_t>(fNumberOfLayers); ++i) {
        // Create unique solid and logical volume for each layer with its own thickness
        G4double thickness = (i < fLayerThicknesses.size()) ? fLayerThicknesses[i] : fSensorThickness;

        G4VSolid* layerSolid = nullptr;
        // Check if this layer is configured as bent (cylindrical segment)
        G4bool isBent = (i < fLayerBentFlags.size()) ? fLayerBentFlags[i] : false;
        if (isBent) {
            // Inner and outer radii for the cylindrical shell
            G4double innerR = (i < fLayerBendRadii.size()) ? fLayerBendRadii[i] : 50.*mm;
            G4double outerR = innerR + thickness;
            // Arc length along the curved direction (defaults to sensorSizeXY)
            G4double arcLen = (i < fLayerArcLengths.size()) ? fLayerArcLengths[i] : sensorSizeXY;
            // Convert arc length to angle (radians)
            G4double deltaPhi = arcLen / innerR; // radians
            // Half-length along the cylinder axis (use sensorSizeXY as sensor length)
            G4double halfLengthAlongAxis = sensorSizeXY / 2.0;

            // Create a tub (cylindrical shell segment) centered on its axis (which is z by default)
            layerSolid = new G4Tubs("SiLayer_" + std::to_string(i),
                                    innerR,
                                    outerR,
                                    halfLengthAlongAxis,
                                    3.141592-deltaPhi/2.0,
                                    deltaPhi);
        } else {
            layerSolid = new G4Box("SiLayer_" + std::to_string(i), 
                                    sensorSizeXY / 2, 
                                    sensorSizeXY / 2, 
                                    thickness / 2);
        }

        auto* layerLogical = new G4LogicalVolume(layerSolid, 
                                                  siMaterial, 
                                                  "SiLayerLog_" + std::to_string(i));
        fLayerLogicals.push_back(layerLogical);

        // Store reference to first layer for backwards compatibility
        if (i == 0) {
            fSiLayerLog = layerLogical;
        }

        // If layer is bent we need to rotate the tub so its cylinder axis aligns with the y-axis
        if (isBent) {
            G4RotationMatrix* rot = new G4RotationMatrix();
            // rotate so tub's z-axis -> x-axis (default bent along X)
            rot->rotateY(90*deg);
            auto* layerPhys = new G4PVPlacement(rot,
                                               G4ThreeVector(0, 0, fLayerZPositions[i] + fLayerBendRadii[i]), // shift position by radius
                                               layerLogical,
                                               "SiLayer_phys_" + std::to_string(i),
                                               fWorldLog,
                                               false,
                                               static_cast<G4int>(i));
            fLayerPhysicals.push_back(layerPhys);
        } else {
            auto* layerPhys = new G4PVPlacement(0, 
                                              G4ThreeVector(0, 0, fLayerZPositions[i]), 
                                              layerLogical, 
                                              "SiLayer_phys_" + std::to_string(i), 
                                              fWorldLog, 
                                              false, 
                                              static_cast<G4int>(i));
            fLayerPhysicals.push_back(layerPhys);
        }
    }
    
    G4cout << "Created " << fLayerPhysicals.size() << " detector layers with individual thicknesses" << G4endl;
}

void DetectorConstruction::SetLayerPositions(const std::vector<G4double>& positions) {
    fLayerZPositions = positions;
    fNumberOfLayers = static_cast<G4int>(positions.size());
    
    G4cout << "Set layer positions: ";
    for (size_t i = 0; i < positions.size(); ++i) {
        G4cout << positions[i]/mm << " mm";
        if (i < positions.size() - 1) G4cout << ", ";
    }
    G4cout << G4endl;
}

void DetectorConstruction::SetLayerThicknesses(const std::vector<G4double>& thicknesses) {
    fLayerThicknesses = thicknesses;
    
    G4cout << "Set layer thicknesses: ";
    for (size_t i = 0; i < thicknesses.size(); ++i) {
        G4cout << thicknesses[i]/um << " um";
        if (i < thicknesses.size() - 1) G4cout << ", ";
    }
    G4cout << G4endl;
}

void DetectorConstruction::SetLayerBent(G4int layerIndex, G4bool bent) {
    if (layerIndex < 0) return;
    size_t idx = static_cast<size_t>(layerIndex);
    if (fLayerBentFlags.size() <= idx) fLayerBentFlags.resize(idx+1, false);
    fLayerBentFlags[idx] = bent;
}

void DetectorConstruction::SetLayerBendRadius(G4int layerIndex, G4double radius) {
    if (layerIndex < 0) return;
    size_t idx = static_cast<size_t>(layerIndex);
    if (fLayerBendRadii.size() <= idx) fLayerBendRadii.resize(idx+1, 50.*mm);
    fLayerBendRadii[idx] = radius;
}

void DetectorConstruction::SetLayerArcLength(G4int layerIndex, G4double arcLength) {
    if (layerIndex < 0) return;
    size_t idx = static_cast<size_t>(layerIndex);
    if (fLayerArcLengths.size() <= idx) fLayerArcLengths.resize(idx+1, 5.*cm);
    fLayerArcLengths[idx] = arcLength;
}

void DetectorConstruction::UpdateGeometry() {
    // Geometry updates only work in Idle state, not after run has started
    // For now, just notify that geometry needs reconstruction
    if (fGeometryConstructed) {
        G4cout << "Warning: Geometry already constructed. Changes will take effect on next run." << G4endl;
        G4RunManager::GetRunManager()->ReinitializeGeometry(true);
    }
}
