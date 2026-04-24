#ifndef B3aActionInitialization_h
#define B3aActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

class B3aActionInitialization : public G4VUserActionInitialization
{
  public:
    B3aActionInitialization();
    ~B3aActionInitialization() override;

    void BuildForMaster() const override;
    void Build() const override;
};

#endif
