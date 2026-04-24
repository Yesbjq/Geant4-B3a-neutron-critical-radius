#ifndef B3aRunAction_h
#define B3aRunAction_h 1

#include "G4UserRunAction.hh"
#include "globals.hh"

class G4Run;
class B3StackingAction;

class B3aRunAction : public G4UserRunAction
{
  public:
    B3aRunAction();
    ~B3aRunAction() override;

    void BeginOfRunAction(const G4Run*) override;
    void EndOfRunAction(const G4Run*) override;
};

#endif
