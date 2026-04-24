#ifndef B3StackingAction_h
#define B3StackingAction_h 1

#include "G4UserStackingAction.hh"
#include "globals.hh"
#include <vector>

class G4Track;

class B3StackingAction : public G4UserStackingAction
{
  public:
    B3StackingAction();
    ~B3StackingAction() override;

    G4ClassificationOfNewTrack ClassifyNewTrack(const G4Track*) override;

    static void BeginEvent();
    static void RegisterBirth(G4double birthTime);
    static void RegisterDeath(G4double deathTime);
    static void FinalizeEvent();

  private:
    static G4int TimeToBin(G4double time);

    static std::vector<G4int> sDifferenceArray;
    static G4int sNumberOfBins;
    static G4double sBinWidth;
    static G4int sCurrentEventID;
    static G4int sEventFissionNeutronCount;
};

#endif
