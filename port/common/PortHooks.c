/* Particles Demo: the lower screen and the 3D depth of the hand port (game/port.c).
   ADAPTATION: Flash has no second screen and no stereo picture; the left eye is the original frame. */
#include "platform/flash/port_hooks.h"

/* the depth of a thing this game says nothing about: a layer that scrolls slower is further away, texts and buttons
   float in front, the level is behind the actors */
static float default_depth(void *object)
{
	const FlxObject *o = object;
	Number sf = o->scrollFactor->x;
	if (sf > 0 && sf < 1) {
		return (float)(0.45 + 0.55 * (1 - sf));
	}
	if (as3_is(object, &FlxText_class) || sf == 0) {
		return -0.45f;
	}
	return as3_is(object, &FlxTilemap_class) ? 0.45f : 0;
}

/* the big sparks fly in front of the screen, the small ones behind it */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	if (as3_is(object, &FlxButton_class) ||
		(PORT_STATE(PlayState) == NULL && as3_is(object, &FlxText_class) && FlxText_get_size(object) < 32)) {
		return false; /* the buttons, and "click to test" of the title screen: the lower screen has them */
	}
	if (as3_is(object, &FlxParticle_class)) {
		*depth = ((const FlxObject *)object)->width >= 2 ? -0.6f : 0.6f;
	} else {
		*depth = default_depth(object);
	}
	return true;
}

/* the three buttons, large enough for a finger (the game is played with the mouse only) */
/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	PortHooks_text(dst, 0, 6, 320, "Particles Demo", 16, 0xFFFFFFFFu, "center", NULL);
	if (PortHooks_buttons(dst, 16, 38, 288, 180) > 0) {
		PortHooks_text(dst, 0, 224, 320, "touch a button", 8, 0xFFA2A2A2u, "center", NULL);
	} else {
		PortHooks_start(dst, "Particles Demo", "A: collision on / off\nB: gravity on / off\nSELECT: quit");
	}
	return true;
}
