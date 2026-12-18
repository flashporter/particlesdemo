/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, theEmitter), 0},
	{(uint16_t)offsetof(PlayState, whitePixel), 0},
	{(uint16_t)offsetof(PlayState, collisionButton), 0},
	{(uint16_t)offsetof(PlayState, gravityButton), 0},
	{(uint16_t)offsetof(PlayState, quitButton), 0},
	{(uint16_t)offsetof(PlayState, collisionGroup), 0},
	{(uint16_t)offsetof(PlayState, wall), 0},
	{(uint16_t)offsetof(PlayState, floor_), 0},
	{(uint16_t)offsetof(PlayState, topText), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 12,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->isGravityOn = false;
	self->isCollisionOn = false;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	int32_t i = 0;
	FlxSprite *_t1;
	FlxSprite *_t2;
	AS3_SELF(self);
	FlxG_set_framerate(60);
	FlxG_set_flashFramerate(60);
	/* Here we actually initialize out emitter */
	/* The parameters are        X   Y                Size (Maximum number of particles the emitter can store) */
	AS3_STORE_FIELD(FlxEmitter *, self, self->theEmitter, FlxEmitter_new(10, ((Number)FlxG_height / 2), 200));
	/* Now by default the emitter is going to have some properties set on it and can be used immediately */
	/* but we're going to change a few things. */
	/* First this emitter is on the side of the screen, and we want to show off the movement of the particles */
	/* so lets make them launch to the right. */
	FlxEmitter_setXSpeed((FlxEmitter *)self->theEmitter, 100, 200);
	/* and lets funnel it a tad */
	FlxEmitter_setYSpeed((FlxEmitter *)self->theEmitter, (-50), 50);
	/* Let's also make our pixels rebound off surfaces */
	AS3_NN(FlxEmitter *, self->theEmitter)->bounce = .8;
	/* Now let's add the emitter to the state. */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->theEmitter);
	/* Now it's almost ready to use, but first we need to give it some pixels to spit out! */
	/* Lets fill the emitter with some white pixels */
	for (i = 0; i < ((Number)(FlxGroup_get_maxSize((FlxGroup *)self->theEmitter)) / 2); i++) {
		AS3_STORE_FIELD(FlxParticle *, self, self->whitePixel, FlxParticle_new());
		FlxSprite_makeGraphic((FlxSprite *)self->whitePixel, 2, 2, 0xFFFFFFFFu, false, NULL);
		AS3_NN(FlxParticle *, self->whitePixel)->visible = false;
		/* Make sure the particle doesn't show up at (0, 0) */
		FlxGroup_add((FlxGroup *)self->theEmitter, (FlxBasic *)self->whitePixel);
		AS3_STORE_FIELD(FlxParticle *, self, self->whitePixel, FlxParticle_new());
		FlxSprite_makeGraphic((FlxSprite *)self->whitePixel, 1, 1, 0xFFFFFFFFu, false, NULL);
		AS3_NN(FlxParticle *, self->whitePixel)->visible = false;
		FlxGroup_add((FlxGroup *)self->theEmitter, (FlxBasic *)self->whitePixel);
	}
	/* Now let's setup some buttons for messing with the emitter. */
	AS3_STORE_FIELD(FlxButton *, self, self->collisionButton, FlxButton_new(2, (Number)(((int64_t)FlxG_height - 22)), "Collision", any_fn(self, (void *)PlayState_onCollision)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->collisionButton);
	AS3_STORE_FIELD(FlxButton *, self, self->gravityButton, FlxButton_new(82, (Number)(((int64_t)FlxG_height - 22)), "Gravity", any_fn(self, (void *)PlayState_onGravity)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->gravityButton);
	AS3_STORE_FIELD(FlxButton *, self, self->quitButton, FlxButton_new(320, (Number)(((int64_t)FlxG_height - 22)), "Quit", any_fn(self, (void *)PlayState_onQuit)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->quitButton);
	/* I'll just leave this here */
	AS3_STORE_FIELD(FlxText *, self, self->topText, FlxText_new(0, 2, FlxG_width, "Welcome", true));
	FlxText_set_alignment(self->topText, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->topText);
	/* Lets setup some walls for our pixels to collide against */
	AS3_STORE_FIELD(FlxGroup *, self, self->collisionGroup, FlxGroup_new(0));
	AS3_STORE_FIELD(FlxSprite *, self, self->wall, FlxSprite_new(100, 100, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self->wall, 10, 100, AS3_UINT(0x50FFFFFF), false, NULL);
	/* Make it darker - easier on the eyes :) */
	_t1 = self->wall, AS3_NN(FlxSprite *, _t1)->visible = (FlxObject_set_solid((FlxObject *)self->wall, false), false);
	/* Set both the visibility AND the solidity to false, in one go */
	AS3_NN(FlxSprite *, self->wall)->immovable = true;
	/* Lets make sure the pixels don't push out wall away! (though it does look funny) */
	FlxGroup_add((FlxGroup *)self->collisionGroup, (FlxBasic *)self->wall);
	/* Duplicate our wall but this time it's a floor to catch gravity affected particles */
	AS3_STORE_FIELD(FlxSprite *, self, self->floor_, FlxSprite_new(10, 267, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self->floor_, (uint32_t)(((int64_t)FlxG_width - 20)), 10, AS3_UINT(0x50FFFFFF), false, NULL);
	_t2 = self->floor_, AS3_NN(FlxSprite *, _t2)->visible = (FlxObject_set_solid((FlxObject *)self->floor_, false), false);
	AS3_NN(FlxSprite *, self->floor_)->immovable = true;
	FlxGroup_add((FlxGroup *)self->collisionGroup, (FlxBasic *)self->floor_);
	/* Please note that this demo makes the walls themselves not collide, for the sake of simplicity. */
	/* Normally you would make the particles have solid = true or false to make them collide or not on creation, */
	/* because in a normal environment your particles probably aren't going to change solidity at a mouse */
	/* click. If they did, you would probably be better suited with emitter.setAll("solid", true) */
	/* I just don't feel that setAll is applicable here(Since I would still have to toggle the walls anyways) */
	/* Don't forget to add the group to the state(Like I did :P) */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->collisionGroup);
	/* Now lets set our emitter free. */
	/* Params:        Explode, Particle Lifespan, Emit rate(in seconds) */
	FlxEmitter_start((FlxEmitter *)self->theEmitter, false, 3, .01, 0);
	/* Let's re show the cursors */
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	flash_ui_Mouse_hide();
}

void PlayState_update(PlayState *self)
{
	AS3_SELF(self);
	/* This is just to make the text at the top fade out */
	if (FlxSprite_get_alpha((FlxSprite *)self->topText) > 0) {
		FlxSprite_set_alpha((FlxSprite *)self->topText, (FlxSprite_get_alpha((FlxSprite *)self->topText) - .01));
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	FlxG_collide((FlxBasic *)self->theEmitter, (FlxBasic *)self->collisionGroup, any_obj(NULL));
}

/* This is run when you flip the collision */
void PlayState_onCollision(PlayState *self)
{
	FlxSprite *_t1;
	FlxSprite *_t2;
	FlxSprite *_t3;
	bool _t4;
	bool _t5;
	AS3_SELF(self);
	self->isCollisionOn = !self->isCollisionOn;
	if (self->isCollisionOn) {
		if (self->isGravityOn) {
			FlxObject_set_solid((FlxObject *)self->floor_, true);
			/* Set the floor to the 'active' collision barrier */
			AS3_NN(FlxSprite *, self->floor_)->visible = true;
			FlxObject_set_solid((FlxObject *)self->wall, false);
			AS3_NN(FlxSprite *, self->wall)->visible = false;
		} else {
			FlxObject_set_solid((FlxObject *)self->floor_, false);
			/* Set the wall to the 'active' collision barrier */
			AS3_NN(FlxSprite *, self->floor_)->visible = false;
			FlxObject_set_solid((FlxObject *)self->wall, true);
			AS3_NN(FlxSprite *, self->wall)->visible = true;
		}
		FlxText_set_text(self->topText, "Collision: ON");
	} else {
		/* Turn off the wall and floor, completely */
		_t1 = self->wall, FlxObject_set_solid((FlxObject *)_t1, (_t5 = ((_t2 = self->floor_, FlxObject_set_solid((FlxObject *)_t2, (_t4 = ((_t3 = self->wall, AS3_NN(FlxSprite *, _t3)->visible = (AS3_NN(FlxSprite *, self->floor_)->visible = false)))))), _t4)));
		FlxText_set_text(self->topText, "Collision: OFF");
	}
	FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	FlxG_log(any_str("Toggle Collision"));
}

/* This is run when you flip the gravity */
void PlayState_onGravity(PlayState *self)
{
	int32_t i = 0;
	AS3_SELF(self);
	self->isGravityOn = !self->isGravityOn;
	if (self->isGravityOn) {
		AS3_NN(FlxEmitter *, self->theEmitter)->gravity = 200;
		if (self->isCollisionOn) {
			AS3_NN(FlxSprite *, self->floor_)->visible = true;
			FlxObject_set_solid((FlxObject *)self->floor_, true);
			AS3_NN(FlxSprite *, self->wall)->visible = false;
			FlxObject_set_solid((FlxObject *)self->wall, false);
		}
		/* Just for the sake of completeness let's go ahead and make this change happen */
		/* to all of the currently emitted particles as well. */
		for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, AS3_NN(FlxEmitter *, self->theEmitter)->members))); i++) {
			AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, ((FlxParticle *)any_cast(List_get(AS3_NN(FlxEmitter *, self->theEmitter)->members, i), &FlxParticle_class)))->acceleration)->y = 200;
			/* Cast the pixel from the emitter as a particle so we can use it */
		}
		FlxText_set_text(self->topText, "Gravity: ON");
	} else {
		AS3_NN(FlxEmitter *, self->theEmitter)->gravity = 0;
		if (self->isCollisionOn) {
			AS3_NN(FlxSprite *, self->wall)->visible = true;
			FlxObject_set_solid((FlxObject *)self->wall, true);
			AS3_NN(FlxSprite *, self->floor_)->visible = false;
			FlxObject_set_solid((FlxObject *)self->floor_, false);
		}
		for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, AS3_NN(FlxEmitter *, self->theEmitter)->members))); i++) {
			AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, ((FlxParticle *)any_cast(List_get(AS3_NN(FlxEmitter *, self->theEmitter)->members, i), &FlxParticle_class)))->acceleration)->y = 0;
		}
		FlxText_set_text(self->topText, "Gravity: OFF");
	}
	FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	FlxG_log(any_str("Toggle Gravity"));
}

/* This just quits - state.destroy() is automatically called upon state changing */
void PlayState_onQuit(PlayState *self)
{
	AS3_SELF(self);
	FlxG_switchState((FlxState *)MenuState_new());
}

void PlayState_static_init(void)
{
}
