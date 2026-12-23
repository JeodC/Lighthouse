#ifndef RANDO_DRAW_ITEM_H
#define RANDO_DRAW_ITEM_H

#include "port/Rando/Types.h"

#include "functions.h"

namespace Rando {

bool CanDrawItem(RandoItemId randoItemId);
void PlayItemVoice(RandoItemId randoItemId);
bool LooksTheSame(RandoItemId a, RandoItemId b);
// In place of an actor's model or sprite, or of a sprite prop.
void DrawItem(RandoItemId randoItemId, Actor* actor, Gfx** gfx, Mtx** mtx);
void DrawItem(RandoItemId randoItemId, const Prop* spriteProp, Gfx** gfx, Mtx** mtx);
// With no actor or prop left to draw in place of. For an item that's a model.
void DrawItem(RandoItemId randoItemId, const f32 position[3], Gfx** gfx, Mtx** mtx);

} // namespace Rando

#endif // RANDO_DRAW_ITEM_H
