#include "G4ParticleHPManager.hh"
#include "G4RunManagerFactory.hh"
#include "G4StepLimiterPhysics.hh"
#include "G4Types.hh"
#include "G4UIExecutive.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"

#include "QGSP_BIC_HP.hh"

#include "B3DetectorConstruction.hh"
#include "B3aActionInitialization.hh"

int main(int argc, char** argv)
{
  G4UIExecutive* ui = nullptr;
  if (argc == 1) {
    ui = new G4UIExecutive(argc, argv);
  }

  auto* runManager =
    G4RunManagerFactory::CreateRunManager(G4RunManagerType::Serial);

  runManager->SetUserInitialization(new B3DetectorConstruction);

  auto* physicsList = new QGSP_BIC_HP();
  physicsList->RegisterPhysics(new G4StepLimiterPhysics());
  runManager->SetUserInitialization(physicsList);

  G4ParticleHPManager::GetInstance()->SetProduceFissionFragments(true);
  runManager->SetUserInitialization(new B3aActionInitialization());

  auto* visManager = new G4VisExecutive;
  visManager->Initialize();

  auto* uiManager = G4UImanager::GetUIpointer();
  if (!ui) {
    const G4String command = "/control/execute ";
    const G4String fileName = argv[1];
    uiManager->ApplyCommand(command + fileName);
  } else {
    uiManager->ApplyCommand("/control/execute init_vis.mac");
    ui->SessionStart();
    delete ui;
  }

  delete visManager;
  delete runManager;
}
