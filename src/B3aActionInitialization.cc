#include "B3aActionInitialization.hh"
#include "B3PrimaryGeneratorAction.hh"
#include "B3StackingAction.hh"
#include "B3SteppingAction.hh"
#include "B3aEventAction.hh"
#include "B3aRunAction.hh"

B3aActionInitialization::B3aActionInitialization() = default;

B3aActionInitialization::~B3aActionInitialization() = default;

void B3aActionInitialization::BuildForMaster() const
{}

void B3aActionInitialization::Build() const
{
  SetUserAction(new B3aRunAction());
  SetUserAction(new B3aEventAction());
  SetUserAction(new B3PrimaryGeneratorAction);
  SetUserAction(new B3StackingAction);
  SetUserAction(new B3SteppingAction);
}
