#ifndef B3SteppingAction_h
#define B3SteppingAction_h 1

#include "G4UserSteppingAction.hh"

class G4Step;

class B3SteppingAction : public G4UserSteppingAction
{
  public:
    B3SteppingAction();
    virtual ~B3SteppingAction();

    virtual void UserSteppingAction(const G4Step* step);
};

#endif
