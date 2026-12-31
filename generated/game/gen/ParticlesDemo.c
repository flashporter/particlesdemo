/* ParticlesDemo.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT ParticlesDemo_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)Sprite_contentBox,
	.DisplayObject_solidRect = (void *)Sprite_solidRect,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.DisplayObject_dropPictures = (void *)DisplayObject_dropPictures,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.DisplayObject_renderLayered = (void *)DisplayObjectContainer_renderLayered,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_addPoints = (void *)DisplayObjectContainer_addPoints,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_underChildren = (void *)DisplayObjectContainer_underChildren,
	.DisplayObject_mouseHitTest = (void *)DisplayObject_mouseHitTest,
	.DisplayObject_staticText = (void *)DisplayObject_staticText,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_contentDrawn = (void *)Sprite_contentDrawn,
	.DisplayObject_contentPolygons = (void *)Sprite_contentPolygons,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.DisplayObject_filterReach = (void *)DisplayObjectContainer_filterReach,
	.EventDispatcher_nativeHears = (void *)DisplayObjectContainer_nativeHears,
	.DisplayObjectContainer_mouseArea = (void *)Sprite_mouseArea,
	.InteractiveObject_tabByItself = (void *)Sprite_tabByItself,
	.EventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef ParticlesDemo_gcRefs[] = {
	{(uint16_t)offsetof(ParticlesDemo, _listeners), 1},
	{(uint16_t)offsetof(ParticlesDemo, _dispatchTarget), 1},
	{(uint16_t)offsetof(ParticlesDemo, name), 0},
	{(uint16_t)offsetof(ParticlesDemo, _mask), 0},
	{(uint16_t)offsetof(ParticlesDemo, _maskOwner), 0},
	{(uint16_t)offsetof(ParticlesDemo, _parent), 0},
	{(uint16_t)offsetof(ParticlesDemo, loadedBy), 0},
	{(uint16_t)offsetof(ParticlesDemo, blendMode), 0},
	{(uint16_t)offsetof(ParticlesDemo, ownFilters), 0},
	{(uint16_t)offsetof(ParticlesDemo, scrollRect), 0},
	{(uint16_t)offsetof(ParticlesDemo, opaqueBackground), 1},
	{(uint16_t)offsetof(ParticlesDemo, accessibilityProperties), 1},
	{(uint16_t)offsetof(ParticlesDemo, scale9Grid), 0},
	{(uint16_t)offsetof(ParticlesDemo, _clipBd), 0},
	{(uint16_t)offsetof(ParticlesDemo, _filterBd), 0},
	{(uint16_t)offsetof(ParticlesDemo, _filterSrcBd), 0},
	{(uint16_t)offsetof(ParticlesDemo, _filterLocBd), 0},
	{(uint16_t)offsetof(ParticlesDemo, _cacheBd), 0},
	{(uint16_t)offsetof(ParticlesDemo, _ct), 0},
	{(uint16_t)offsetof(ParticlesDemo, _hitBox), 0},
	{(uint16_t)offsetof(ParticlesDemo, holder), 0},
	{(uint16_t)offsetof(ParticlesDemo, focusRect), 1},
	{(uint16_t)offsetof(ParticlesDemo, contextMenu), 1},
	{(uint16_t)offsetof(ParticlesDemo, accessibilityImplementation), 0},
	{(uint16_t)offsetof(ParticlesDemo, _children), 0},
	{(uint16_t)offsetof(ParticlesDemo, _outline), 0},
	{(uint16_t)offsetof(ParticlesDemo, _still), 0},
	{(uint16_t)offsetof(ParticlesDemo, hitArea), 0},
	{(uint16_t)offsetof(ParticlesDemo, _soundTransform), 0},
	{(uint16_t)offsetof(ParticlesDemo, _graphics), 0},
	{(uint16_t)offsetof(ParticlesDemo, _dropTarget), 0},
	{(uint16_t)offsetof(ParticlesDemo, _state), 0},
	{(uint16_t)offsetof(ParticlesDemo, _mouse), 0},
	{(uint16_t)offsetof(ParticlesDemo, _iState), 0},
	{(uint16_t)offsetof(ParticlesDemo, _requestedState), 0},
	{(uint16_t)offsetof(ParticlesDemo, _focus), 0},
	{(uint16_t)offsetof(ParticlesDemo, _soundTray), 0},
	{(uint16_t)offsetof(ParticlesDemo, _soundTrayBars), 0},
	{(uint16_t)offsetof(ParticlesDemo, _debugger), 0},
	{(uint16_t)offsetof(ParticlesDemo, _replay), 0},
	{(uint16_t)offsetof(ParticlesDemo, _replayCancelKeys), 0},
	{(uint16_t)offsetof(ParticlesDemo, _replayCallback), 1},
};
const As3Class ParticlesDemo_class = {
	"ParticlesDemo", &FlxGame_class, (void *(*)(void))ParticlesDemo_new,
	.gvt = &ParticlesDemo_gvt,
	.gcRefs = ParticlesDemo_gcRefs,
	.gcRefCount = 42,
};

ParticlesDemo *ParticlesDemo_new(void)
{
	if (!ParticlesDemo_inited)
		ParticlesDemo_static_init();
	ParticlesDemo *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ParticlesDemo_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	ParticlesDemo_ctor(self);
	return self;
}

void ParticlesDemo_ctor(ParticlesDemo *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 400, 300, &MenuState_class, 1, 20, 20, false));
}

bool ParticlesDemo_inited;
void ParticlesDemo_static_init(void)
{
	if (ParticlesDemo_inited)
		return;
	ParticlesDemo_inited = true;
	FlxGame_static_init();
}
