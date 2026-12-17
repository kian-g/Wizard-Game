#include <SDL3/SDL.h>

#include "game_settings.h"

extern Uint32 GAME_EVENT_TYPE;

void register_events(void);
void emit_game_event(EventType type, void* data1, void* data2);