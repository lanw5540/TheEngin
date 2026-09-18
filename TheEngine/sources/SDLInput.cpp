#include "SDLInput.h"
#include "SDL.h"
int SDLInput::Init() {
	return 0;
}

SDLInput::~SDLInput(){
	SDL_Event _event;
	while (SDL_PollEvent(&_event)) {
		switch (_event.type) {
		case SDL_QUIT:
		//	Exit();
			break;
		}
	}
}

void SDLInput::InputProcess(){

}



