#ifndef DetectorConstructionMessenger_hh
#define DetectorConstructionMessenger_hh

#include "globals.hh"
#include "G4UImessenger.hh"

class DetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithAString;
class G4UIcmdWithoutParameter;

class DetectorConstructionMessenger : public G4UImessenger
{
public:
    DetectorConstructionMessenger(DetectorConstruction* detector);
    virtual ~DetectorConstructionMessenger();
    
    virtual void SetNewValue(G4UIcommand* command, G4String newValue) override;
    
private:
    DetectorConstruction* fDetectorConstruction;
    G4UIdirectory* fDetectorDirectory;
    G4UIcmdWithAString* fSetLayerPositionsCmd;
    G4UIcmdWithAString* fSetLayerThicknessesCmd;
    G4UIcmdWithoutParameter* fUpdateGeometryCmd;
    // New commands for bent layer control
    G4UIcmdWithAString* fSetLayerBentCmd;
    G4UIcmdWithAString* fSetLayerBendRadiusCmd;
    G4UIcmdWithAString* fSetLayerArcLengthCmd;
};

#endif