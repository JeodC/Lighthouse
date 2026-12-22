/*
 *  No Logic puts the pool's items on its checks in a shuffled order. Such a
 *  file may be impossible to finish.
 */

#include "Logic.h"

namespace Rando {
namespace Logic {
void ApplyNoLogic(const std::vector<RandoCheckId>& checkPool, std::vector<RandoItemId> itemPool, Placement& placement,
                  std::mt19937& random) {
    Shuffle(itemPool, random);
    for (size_t i = 0; i < checkPool.size(); i++) {
        placement[checkPool[i]] = itemPool[i];
    }
}

} // namespace Logic

} // namespace Rando
