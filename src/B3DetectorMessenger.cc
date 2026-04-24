#include "B3DetectorMessenger.hh"
#include "B3DetectorConstruction.hh"

#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAnInteger.hh"
#include "G4UIdirectory.hh"

B3DetectorMessenger::B3DetectorMessenger(B3DetectorConstruction* detector)
 : G4UImessenger(),
   fDetector(detector),
   fDetectorDirectory(nullptr),
   fTargetRadiusCmd(nullptr),
   fMaxGlobalTimeCmd(nullptr),
   fMaxNeutronCountCmd(nullptr)
{
  fDetectorDirectory = new G4UIdirectory("/detector/");
  fDetectorDirectory->SetGuidance("Detector control commands.");

  fTargetRadiusCmd = new G4UIcmdWithADoubleAndUnit("/detector/targetRadius", this);
  fTargetRadiusCmd->SetGuidance("Set the uranium target sphere radius.");
  fTargetRadiusCmd->SetParameterName("radius", false);
  fTargetRadiusCmd->SetDefaultUnit("cm");
  fTargetRadiusCmd->SetUnitCandidates("mm cm m");
  fTargetRadiusCmd->SetRange("radius>0.");
  fTargetRadiusCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  fMaxGlobalTimeCmd = new G4UIcmdWithADoubleAndUnit("/detector/maxGlobalTime", this);
  fMaxGlobalTimeCmd->SetGuidance("Set the maximum global time allowed for particle tracking.");
  fMaxGlobalTimeCmd->SetParameterName("maxTime", false);
  fMaxGlobalTimeCmd->SetDefaultUnit("ns");
  fMaxGlobalTimeCmd->SetUnitCandidates("ps ns us ms s");
  fMaxGlobalTimeCmd->SetRange("maxTime>0.");
  fMaxGlobalTimeCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  fMaxNeutronCountCmd = new G4UIcmdWithAnInteger("/detector/maxNeutronCount", this);
  fMaxNeutronCountCmd->SetGuidance("Set the maximum total neutron count allowed in one event.");
  fMaxNeutronCountCmd->SetParameterName("maxCount", false);
  fMaxNeutronCountCmd->SetRange("maxCount>0");
  fMaxNeutronCountCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}

B3DetectorMessenger::~B3DetectorMessenger()
{
  delete fMaxNeutronCountCmd;
  delete fMaxGlobalTimeCmd;
  delete fTargetRadiusCmd;
  delete fDetectorDirectory;
}

void B3DetectorMessenger::SetNewValue(G4UIcommand* command, G4String value)
{
  if (command == fTargetRadiusCmd) {
    fDetector->SetTargetRadius(fTargetRadiusCmd->GetNewDoubleValue(value));
  } else if (command == fMaxGlobalTimeCmd) {
    fDetector->SetMaxGlobalTime(fMaxGlobalTimeCmd->GetNewDoubleValue(value));
  } else if (command == fMaxNeutronCountCmd) {
    fDetector->SetMaxNeutronCount(fMaxNeutronCountCmd->GetNewIntValue(value));
  }
}
