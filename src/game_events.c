#include "game_events.h"

#include "game_settings.h"
#include "util/ansi_colors.h"

// SDL assigns a unique event type ID in its event queue
Uint32 GAME_EVENT_TYPE = 0;

void register_events(void) {
	GAME_EVENT_TYPE = SDL_RegisterEvents(1);

	if (GAME_EVENT_TYPE == 0) {
		LOG_ERR("SDL failed to register custom SDL events: %s", SDL_GetError());
	}
}

void emit_game_event(EventType type, void* data1, void* data2) {
	SDL_Event event;
	SDL_zero(event);

	event.type		 = GAME_EVENT_TYPE;
	event.user.code	 = (Sint32)type;
	event.user.data1 = data1;
	event.user.data2 = data2;

	SDL_PushEvent(&event);
}