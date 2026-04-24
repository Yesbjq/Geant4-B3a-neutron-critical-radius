#include "B3StackingAction.hh"
#include "B3Analysis.hh"
#include "B3DetectorConstruction.hh"

#include "G4Event.hh"
#include "G4EventManager.hh"
#include "G4HadronicProcessType.hh"
#include "G4Neutron.hh"
#include "G4NeutrinoE.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"

#include <algorithm>
#include <cmath>

std::vector<G4int> B3StackingAction::sDifferenceArray;
G4int B3StackingAction::sNumberOfBins = 0;
G4double B3StackingAction::sBinWidth = 10.0 * ns;
G4int B3StackingAction::sCurrentEventID = -1;
G4int B3StackingAction::sEventFissionNeutronCount = 0;


G4int B3StackingAction::TimeToBin(G4double time)
{
  if (time < 0.) {
    return -1;
  }
  return static_cast<G4int>(std::floor(time / sBinWidth));
}

void B3StackingAction::BeginEvent()
{
  const auto* event = G4EventManager::GetEventManager()->GetConstCurrentEvent();
  sCurrentEventID = event ? event->GetEventID() : -1;
  sEventFissionNeutronCount = 0;
  const auto maxGlobalTime = B3DetectorConstruction::GetMaxGlobalTime();
  sBinWidth = 1.0 * ns;
  sNumberOfBins = std::max<G4int>(1, static_cast<G4int>(std::ceil(maxGlobalTime / sBinWidth)) + 1);
  sDifferenceArray.assign(sNumberOfBins + 2, 0);
}

void B3StackingAction::RegisterBirth(G4double birthTime)
{
  const G4int bin = TimeToBin(birthTime);
  if (bin >= 0 && bin < static_cast<G4int>(sDifferenceArray.size())) {
    sDifferenceArray[bin] += 1;
  }
}

void B3StackingAction::RegisterDeath(G4double deathTime)
{
  const G4int bin = TimeToBin(deathTime);
  if (bin >= 0 && bin < static_cast<G4int>(sDifferenceArray.size())) {
    sDifferenceArray[bin] -= 1;
  }
}

void B3StackingAction::FinalizeEvent()
{
  if (sDifferenceArray.empty()) {
    return;
  }

  std::vector<G4int> population(sNumberOfBins + 1);
  G4int current = 0;
  G4int lastNonZeroBin = -1;
  for (G4int bin = 0; bin <= sNumberOfBins; ++bin) {
    current += sDifferenceArray[bin];
    population[bin] = current;
    if (current != 0) {
      lastNonZeroBin = bin;
    }
  }

  if (lastNonZeroBin < 0) {
    return;
  }

  auto* analysisManager = G4AnalysisManager::Instance();
  for (G4int bin = 0; bin <= lastNonZeroBin; ++bin) {
    analysisManager->FillNtupleIColumn(0, sCurrentEventID);
    analysisManager->FillNtupleDColumn(1, bin * sBinWidth / ns);
    analysisManager->FillNtupleIColumn(2, population[bin]);
    analysisManager->AddNtupleRow();
  }
}

B3StackingAction::B3StackingAction() = default;

B3StackingAction::~B3StackingAction() = default;

G4ClassificationOfNewTrack B3StackingAction::ClassifyNewTrack(const G4Track* track)
{
  const G4double trackGlobalTime = track->GetGlobalTime();

  if (track->GetDefinition() == G4Neutron::Neutron()) {
    if (trackGlobalTime > B3DetectorConstruction::GetMaxGlobalTime()) {
      G4EventManager::GetEventManager()->AbortCurrentEvent();
      return fKill;
    }

    RegisterBirth(trackGlobalTime);

    const auto* creatorProcess = track->GetCreatorProcess();
    const G4bool isFissionNeutron =
      track->GetParentID() != 0 &&
      creatorProcess &&
      creatorProcess->GetProcessType() == fHadronic &&
      creatorProcess->GetProcessSubType() == fFission;

    if (isFissionNeutron) {
      ++sEventFissionNeutronCount;
      const G4int maxNeutronCount = B3DetectorConstruction::GetMaxNeutronCount();
      if (maxNeutronCount > 0 && sEventFissionNeutronCount > maxNeutronCount) {
        G4EventManager::GetEventManager()->AbortCurrentEvent();
        return fKill;
      }
    }
  }

  if (track->GetParentID() == 0) return fUrgent;
  if (track->GetDefinition() == G4NeutrinoE::NeutrinoE()) return fKill;
  return fUrgent;
}
