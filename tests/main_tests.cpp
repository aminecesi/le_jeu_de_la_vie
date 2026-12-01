// Point d'entrée des tests seuls : "make tests" puis "./tests_unitaires".
// Dans le programme final, on peut aussi appeler lancerTestsUnitaires()
// depuis le main principal avec une option "--tests".
#include "TestsUnitaires.h"

int main() {
    return lancerTestsUnitaires() == 0 ? 0 : 1;
}
