#include "DetectorConstructionMessenger.hh"
#include "DetectorConstruction.hh"
#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4SystemOfUnits.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include <sstream>
#include <string>

DetectorConstructionMessenger::DetectorConstructionMessenger(DetectorConstruction* detector)
    : G4UImessenger(), fDetectorConstruction(detector)
{
    // Create directory for detector commands
    fDetectorDirectory = new G4UIdirectory("/detector/");
    fDetectorDirectory->SetGuidance("Detector construction commands");
    
    // Command to set layer Z positions
    fSetLayerPositionsCmd = new G4UIcmdWithAString("/detector/setLayerPositions", this);
    fSetLayerPositionsCmd->SetGuidance("Set Z positions of detector layers");
    fSetLayerPositionsCmd->SetGuidance("Format: space-separated values in mm");
    fSetLayerPositionsCmd->SetGuidance("Example: /detector/setLayerPositions 0 50 75 129.05 200 225 275");
    fSetLayerPositionsCmd->SetParameterName("positions", false);
    fSetLayerPositionsCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
    
    // Command to set layer thicknesses
    fSetLayerThicknessesCmd = new G4UIcmdWithAString("/detector/setLayerThicknesses", this);
    fSetLayerThicknessesCmd->SetGuidance("Set thicknesses of detector layers");
    fSetLayerThicknessesCmd->SetGuidance("Format: space-separated values in micrometers (um)");
    fSetLayerThicknessesCmd->SetGuidance("Example: /detector/setLayerThicknesses 50 50 50 50 50 50 50");
    fSetLayerThicknessesCmd->SetGuidance("Note: Number of thicknesses should match number of layers");
    fSetLayerThicknessesCmd->SetParameterName("thicknesses", false);
    fSetLayerThicknessesCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
    
    // Command to update geometry after changes
    fUpdateGeometryCmd = new G4UIcmdWithoutParameter("/detector/updateGeometry", this);
    fUpdateGeometryCmd->SetGuidance("Update detector geometry with new parameters");
    fUpdateGeometryCmd->AvailableForStates(G4State_Idle);

    // Command to set a single layer to bent or flat: /detector/setLayerBent <index> <0|1>
    fSetLayerBentCmd = new G4UIcmdWithAString("/detector/setLayerBent", this);
    fSetLayerBentCmd->SetGuidance("Set a specific layer bent (1) or flat (0)");
    fSetLayerBentCmd->SetGuidance("Format: <layerIndex> <0|1>");
    fSetLayerBentCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    // Command to set bend radius for a layer: /detector/setLayerBendRadius <index> <value><unit>
    fSetLayerBendRadiusCmd = new G4UIcmdWithAString("/detector/setLayerBendRadius", this);
    fSetLayerBendRadiusCmd->SetGuidance("Set bend radius for a layer (e.g. 50 mm)");
    fSetLayerBendRadiusCmd->SetGuidance("Format: <layerIndex> <value>[unit]");
    fSetLayerBendRadiusCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

    // Command to set arc length for a layer: /detector/setLayerArcLength <index> <value><unit>
    fSetLayerArcLengthCmd = new G4UIcmdWithAString("/detector/setLayerArcLength", this);
    fSetLayerArcLengthCmd->SetGuidance("Set arc length covered by bent sensor (e.g. 50 mm)");
    fSetLayerArcLengthCmd->SetGuidance("Format: <layerIndex> <value>[unit]");
    fSetLayerArcLengthCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

DetectorConstructionMessenger::~DetectorConstructionMessenger()
{
    delete fSetLayerPositionsCmd;
    delete fSetLayerThicknessesCmd;
    delete fUpdateGeometryCmd;
    delete fSetLayerBentCmd;
    delete fSetLayerBendRadiusCmd;
    delete fSetLayerArcLengthCmd;
    delete fDetectorDirectory;
}

void DetectorConstructionMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fSetLayerPositionsCmd) {
        // Parse space-separated Z positions
        std::vector<G4double> positions;
        std::istringstream iss(newValue);
        std::string token;
        
        while (iss >> token) {
            try {
                G4double position = std::stod(token) * mm; // Convert mm to Geant4 units
                positions.push_back(position);
            } catch (const std::exception& e) {
                G4cerr << "Error parsing position: " << token << G4endl;
                return;
            }
        }
        
        if (!positions.empty()) {
            fDetectorConstruction->SetLayerPositions(positions);
            G4cout << "Set " << positions.size() << " layer positions" << G4endl;
        } else {
            G4cerr << "No valid positions provided" << G4endl;
        }
    }
    else if (command == fSetLayerThicknessesCmd) {
        // Parse space-separated thicknesses
        std::vector<G4double> thicknesses;
        std::istringstream iss(newValue);
        std::string token;
        
        while (iss >> token) {
            try {
                G4double thickness = std::stod(token) * um; // Convert um to Geant4 units
                thicknesses.push_back(thickness);
            } catch (const std::exception& e) {
                G4cerr << "Error parsing thickness: " << token << G4endl;
                return;
            }
        }
        
        if (!thicknesses.empty()) {
            fDetectorConstruction->SetLayerThicknesses(thicknesses);
            G4cout << "Set " << thicknesses.size() << " layer thicknesses" << G4endl;
        } else {
            G4cerr << "No valid thicknesses provided" << G4endl;
        }
    }
    else if (command == fUpdateGeometryCmd) {
        fDetectorConstruction->UpdateGeometry();
        G4cout << "Geometry updated" << G4endl;
    }
    else if (command == fSetLayerBentCmd) {
        // Expect two tokens: index and 0/1
        std::istringstream iss(newValue);
        int idx; int flag;
        if (!(iss >> idx >> flag)) {
            G4cerr << "Usage: /detector/setLayerBent <index> <0|1>" << G4endl;
            return;
        }
        fDetectorConstruction->SetLayerBent(idx, (flag != 0));
        G4cout << "Set layer " << idx << " bent=" << (flag!=0) << G4endl;
    }
    else if (command == fSetLayerBendRadiusCmd) {
        // Expect: index value[unit]
        std::istringstream iss(newValue);
        int idx; std::string token;
        if (!(iss >> idx >> token)) {
            G4cerr << "Usage: /detector/setLayerBendRadius <index> <value>[unit]" << G4endl;
            return;
        }
        try {
            // Use stod to parse the numeric part; rely on user to provide unit suffix compatible with stod (we'll accept mm/cm by parsing manually)
            // Accept formats like "50 mm" or "50mm" or "5 cm"
            double value = 0.0;
            std::string numStr = token;
            std::string unitStr = "";
            // If token contains letters, separate them
            size_t pos = token.find_first_not_of("0123456789+-.eE");
            if (pos != std::string::npos) {
                numStr = token.substr(0, pos);
                unitStr = token.substr(pos);
            }
            value = std::stod(numStr);
            // Default unit mm
            double converted = value * mm;
            if (unitStr == "cm") converted = value * cm;
            else if (unitStr == "m") converted = value * m;
            else if (unitStr == "um") converted = value * um;
            // else default mm
            fDetectorConstruction->SetLayerBendRadius(idx, converted);
            G4cout << "Set layer " << idx << " bend radius=" << converted/mm << " mm" << G4endl;
        } catch (const std::exception& e) {
            G4cerr << "Error parsing bend radius token: " << token << G4endl;
        }
    }
    else if (command == fSetLayerArcLengthCmd) {
        std::istringstream iss(newValue);
        int idx; std::string token;
        if (!(iss >> idx >> token)) {
            G4cerr << "Usage: /detector/setLayerArcLength <index> <value>[unit]" << G4endl;
            return;
        }
        try {
            double value = 0.0;
            std::string numStr = token;
            std::string unitStr = "";
            size_t pos = token.find_first_not_of("0123456789+-.eE");
            if (pos != std::string::npos) {
                numStr = token.substr(0, pos);
                unitStr = token.substr(pos);
            }
            value = std::stod(numStr);
            double converted = value * mm;
            if (unitStr == "cm") converted = value * cm;
            else if (unitStr == "m") converted = value * m;
            else if (unitStr == "um") converted = value * um;
            fDetectorConstruction->SetLayerArcLength(idx, converted);
            G4cout << "Set layer " << idx << " arc length=" << converted/mm << " mm" << G4endl;
        } catch (const std::exception& e) {
            G4cerr << "Error parsing arc length token: " << token << G4endl;
        }
    }
}