#ifndef DetectorConstruction_hh
#define DetectorConstruction_hh

#include "G4VUserDetectorConstruction.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "globals.hh"
#include <vector>

class G4VPhysicalVolume;
class DetectorConstructionMessenger;

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
    DetectorConstruction();
    virtual ~DetectorConstruction();

    virtual G4VPhysicalVolume* Construct();
    virtual void ConstructSDandField() override;
    
    // Setters for configurable parameters
    void SetNumberOfLayers(G4int layers) { fNumberOfLayers = layers; }
    void SetSensorThickness(G4double thickness) { fSensorThickness = thickness; }
    void SetLayerPositions(const std::vector<G4double>& positions);
    void SetLayerThicknesses(const std::vector<G4double>& thicknesses);
    // New setters to support bent (cylindrical) sensor layers
    void SetLayerBentFlags(const std::vector<G4bool>& flags) { fLayerBentFlags = flags; }
    void SetLayerBent(G4int layerIndex, G4bool bent);
    void SetLayerBendRadii(const std::vector<G4double>& radii) { fLayerBendRadii = radii; }
    void SetLayerBendRadius(G4int layerIndex, G4double radius);
    void SetLayerArcLengths(const std::vector<G4double>& arcLengths) { fLayerArcLengths = arcLengths; }
    void SetLayerArcLength(G4int layerIndex, G4double arcLength);
    void UpdateGeometry();
    
    // Getter for logical volume of the silicon layers, used in SteppingAction
    G4LogicalVolume* GetSiLayerLog() const { return fSiLayerLog; }

private:
    void CreateLayers();
    
    G4LogicalVolume* fSiLayerLog;
    G4LogicalVolume* fWorldLog;
    G4VPhysicalVolume* fWorldPhys;
    G4int fNumberOfLayers;
    G4double fSensorThickness;
    std::vector<G4double> fLayerZPositions;
    std::vector<G4double> fLayerThicknesses;
    // Per-layer options for bent (cylindrical) sensors
    std::vector<G4bool> fLayerBentFlags;        // true -> create as cylindrical segment
    std::vector<G4double> fLayerBendRadii;     // inner radius of cylindrical shell
    std::vector<G4double> fLayerArcLengths;    // arc length (mm) along the radius that the sensor covers
    std::vector<G4LogicalVolume*> fLayerLogicals;
    std::vector<G4VPhysicalVolume*> fLayerPhysicals;
    DetectorConstructionMessenger* fMessenger;
    G4bool fGeometryConstructed;
};

#endif
