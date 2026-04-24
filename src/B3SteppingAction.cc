#include "B3SteppingAction.hh"
#include "B3DetectorConstruction.hh"
#include "B3StackingAction.hh"

#include "G4Neutron.hh"
#include "G4Step.hh"
#include "G4Track.hh"

B3SteppingAction::B3SteppingAction()
 : G4UserSteppingAction()
{}

B3SteppingAction::~B3SteppingAction()
{}

void B3SteppingAction::UserSteppingAction(const G4Step* step)
{
  auto* track = step->GetTrack();
  if (!track) {
    return;
  }

  if (track->GetDefinition() == G4Neutron::Neutron()) {
    const auto status = track->GetTrackStatus();
    if (status == fStopAndKill || status == fKillTrackAndSecondaries) {
      B3StackingAction::RegisterDeath(track->GetGlobalTime());
    }
  }

  if (track->GetGlobalTime() > B3DetectorConstruction::GetMaxGlobalTime()) {
    track->SetTrackStatus(fStopAndKill);
  }
}
