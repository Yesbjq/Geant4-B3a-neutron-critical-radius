#ifndef B3DetectorMessenger_h
#define B3DetectorMessenger_h 1

#include "G4UImessenger.hh"

class B3DetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWithAnInteger;

class B3DetectorMessenger : public G4UImessenger
{
  public:
    explicit B3DetectorMessenger(B3DetectorConstruction* detector);
    virtual ~B3DetectorMessenger();

    virtual void SetNewValue(G4UIcommand* command, G4String value);

  private:
    B3DetectorConstruction* fDetector;
    G4UIdirectory* fDetectorDirectory;
    G4UIcmdWithADoubleAndUnit* fTargetRadiusCmd;
    G4UIcmdWithADoubleAndUnit* fMaxGlobalTimeCmd;
    G4UIcmdWithAnInteger* fMaxNeutronCountCmd;
};

#endif
