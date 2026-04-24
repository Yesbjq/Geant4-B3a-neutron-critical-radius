//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//

/// \file B3DetectorConstruction.cc
/// \brief Implementation of the B3DetectorConstruction class

#include "B3DetectorConstruction.hh"
#include "B3DetectorMessenger.hh"

#include "G4NistManager.hh"
#include "G4Isotope.hh"
#include "G4Element.hh"
#include "G4Material.hh"
#include "G4Box.hh"
#include "G4Orb.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4Transform3D.hh"
#include "G4UserLimits.hh"
#include "G4VisAttributes.hh"
#include "G4PhysicalConstants.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

#include <algorithm>
#include <limits>

G4double B3DetectorConstruction::fgCurrentTargetRadius = 5.*cm;
G4double B3DetectorConstruction::fgMaxGlobalTime = std::numeric_limits<G4double>::max();
G4int B3DetectorConstruction::fgMaxNeutronCount = -1;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

B3DetectorConstruction::B3DetectorConstruction()
: G4VUserDetectorConstruction(),
  fCheckOverlaps(true),
  fTargetRadius(5.*cm),
  fUserLimits(new G4UserLimits()),
  fMessenger(nullptr)
{
  DefineMaterials();
  fgCurrentTargetRadius = fTargetRadius;
  fUserLimits->SetUserMaxTime(fgMaxGlobalTime);
  fMessenger = new B3DetectorMessenger(this);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

B3DetectorConstruction::~B3DetectorConstruction()
{
  delete fMessenger;
  delete fUserLimits;
}

G4double B3DetectorConstruction::GetMaxGlobalTime()
{
  return fgMaxGlobalTime;
}

G4double B3DetectorConstruction::GetCurrentTargetRadius()
{
  return fgCurrentTargetRadius;
}

G4int B3DetectorConstruction::GetMaxNeutronCount()
{
  return fgMaxNeutronCount;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void B3DetectorConstruction::DefineMaterials()
{
  if (G4Material::GetMaterial("Galactic", false) == nullptr) {
    new G4Material("Galactic", 1., 1.01*g/mole, universe_mean_density,
                   kStateGas, 2.73*kelvin, 3.e-18*pascal);
  }

  if (G4Material::GetMaterial("EnrichedU", false) == nullptr) {
    auto* U235 = new G4Isotope("U235", 92, 235, 235.0439299*g/mole);
    auto* U238 = new G4Isotope("U238", 92, 238, 238.0507882*g/mole);

    auto* enrichedU = new G4Element("EnrichedUElement", "U", 2);
    enrichedU->AddIsotope(U235, 60.*perCent);
    enrichedU->AddIsotope(U238, 40.*perCent);

    auto* uraniumMetal = new G4Material("EnrichedU", 19.*g/cm3, 1);
    uraniumMetal->AddElement(enrichedU, 100.*perCent);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* B3DetectorConstruction::Construct()
{
  G4Material* default_mat = G4Material::GetMaterial("Galactic");
  G4Material* uranium_mat = G4Material::GetMaterial("EnrichedU");

  G4double world_size = 2.4 * fTargetRadius;

  G4Box* solidWorld =
    new G4Box("World",
       0.5*world_size, 0.5*world_size, 0.5*world_size);

  G4LogicalVolume* logicWorld =
    new G4LogicalVolume(solidWorld,
                        default_mat,
                        "World");
  logicWorld->SetUserLimits(fUserLimits);

  G4VPhysicalVolume* physWorld =
    new G4PVPlacement(0,
                      G4ThreeVector(),
                      logicWorld,
                      "World",
                      0,
                      false,
                      0,
                      fCheckOverlaps);

  G4Orb* solidTarget = new G4Orb("Target", fTargetRadius);

  G4LogicalVolume* logicTarget =
    new G4LogicalVolume(solidTarget,
                        uranium_mat,
                        "TargetLV");
  logicTarget->SetUserLimits(fUserLimits);

  new G4PVPlacement(0,
                    G4ThreeVector(),
                    logicTarget,
                    "Target",
                    logicWorld,
                    false,
                    0,
                    fCheckOverlaps);

  logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

  G4cout << *(G4Material::GetMaterialTable()) << G4endl;

  return physWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void B3DetectorConstruction::ConstructSDandField()
{
  // The current detector model only builds a spherical uranium target.
  // No sensitive detectors or primitive scorers are attached in this setup.
}

void B3DetectorConstruction::SetTargetRadius(G4double radius)
{
  if (radius <= 0.) {
    G4Exception("B3DetectorConstruction::SetTargetRadius", "B3aGeom001",
                JustWarning, "Target radius must be positive.");
    return;
  }

  fTargetRadius = radius;
  fgCurrentTargetRadius = fTargetRadius;

  auto* runManager = G4RunManager::GetRunManager();
  if (runManager) {
    runManager->ReinitializeGeometry();
  }
}

void B3DetectorConstruction::SetMaxGlobalTime(G4double time)
{
  if (time <= 0.) {
    G4Exception("B3DetectorConstruction::SetMaxGlobalTime", "B3aTime001",
                JustWarning, "Maximum global time must be positive.");
    return;
  }

  fgMaxGlobalTime = time;
  if (fUserLimits) {
    fUserLimits->SetUserMaxTime(fgMaxGlobalTime);
  }
}

void B3DetectorConstruction::SetMaxNeutronCount(G4int count)
{
  if (count <= 0) {
    G4Exception("B3DetectorConstruction::SetMaxNeutronCount", "B3aCount001",
                JustWarning, "Maximum neutron count must be positive.");
    return;
  }

  fgMaxNeutronCount = count;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
