#include "B3Analysis.hh"
#include "B3aRunAction.hh"
#include "G4Run.hh"
#include "G4RunManager.hh"

B3aRunAction::B3aRunAction()
{
  auto* analysisManager = G4AnalysisManager::Instance();
  analysisManager->SetFileName("neutron_population.root");
  analysisManager->SetVerboseLevel(0);  // Reduce verbosity
  analysisManager->CreateNtuple("neutrons", "Neutron population N(t)");
  analysisManager->CreateNtupleIColumn("eventID");
  analysisManager->CreateNtupleDColumn("time");
  analysisManager->CreateNtupleIColumn("neutronPopulation");
  analysisManager->FinishNtuple();
}

B3aRunAction::~B3aRunAction()
{
  delete G4AnalysisManager::Instance();
}

void B3aRunAction::BeginOfRunAction(const G4Run* run)
{
  (void)run;
  G4RunManager::GetRunManager()->SetRandomNumberStore(false);
  G4AnalysisManager::Instance()->OpenFile();
}

void B3aRunAction::EndOfRunAction(const G4Run* run)
{
  const G4int nofEvents = run->GetNumberOfEvent();
  auto* analysisManager = G4AnalysisManager::Instance();
  if (nofEvents == 0) {
    analysisManager->CloseFile(false);
    return;
  }

  analysisManager->Write();
  analysisManager->CloseFile();
}
