#include <feel/keys.h>

#include <glm/glm.hpp>

#include <mutex>

//ADDING NEW KEYS

// OVERRIDE OR CREATE A MAPPEDKEY under Keys struct in keys.h 
// also define a keyCode for that perticular key.
// in the setupDefaultKeys() add the key to the list using the setKey function
// additionally you can enable loacking to only hit once per hit per LOOP (as sdl runs on a seperate loop that can be inconsistent with the engines loop)

// Now the key runs and processes hits.
// To access the key use the GetInastance functio to access the singlton and traverse the mappedKey vertor using the key code created earlier.

// Extensions are a way to get pollEvents to other classes. This featuer is mainly required for Imgui but can be used in many other libraries.
// Extensions are executed first. Before any events and keys.

class FeelPollEventExtension {
public:
	virtual void pollEvent(SDL_Event& event) {};
	virtual void keyHit(MappedKey key) {};
};



class Feel {
	std::vector<FeelKey*> keys = {};
	std::vector<FeelEvent*> events = {};

	std::vector<FeelPollEventExtension*> extensions = {};
	
	static Feel* pinstance_;
	static std::mutex mutex_;
protected:

	Feel() {
		setupDefaultEvents();
		setupDefaultKeys();
	};
	~Feel() {};

public:

	Feel(Feel& copy) = delete;
	void operator=(const Feel&) = delete;

	static Feel* GetInstance();

	Keys mappedKeys = Keys();
	Events mappedEvents = Events();

	FeelMouse mouse = FeelMouse();

	FeelKey* setKey(uint32_t keyCode, MKeyCode mkeyCode, std::vector<FeelKey*> heldKeys = {}) {
		FeelKey* newKey = new FeelKey(keyCode, mkeyCode, heldKeys);
		keys.push_back(std::move(newKey));
		return keys.at(keys.size() -1 );
	}

	FeelEvent* setEvent(SDL_EventType eventType) {
		FeelEvent* newEvent = new FeelEvent(eventType);
		events.push_back(std::move(newEvent));
		return events.back();
	}

	void setupDefaultKeys();
	void setupDefaultEvents();

	void updateFeel() {

		this->flush(); // reset all locking keys
		
		mouse.resetValues();

		SDL_Event event;

		while (SDL_PollEvent(&event))
		{
			for (const auto& extension : extensions)
			{
				extension->pollEvent(event);
			}

			mouse.updateMousePos(event);
			

			for (auto& key : keys)
			{
				if (key->checkHit(event))
				{
					for (const auto& extension : extensions)
					{
						extension->keyHit(key);
					}
				}
			}
			for (auto& evt : events)
			{
				evt->checkEvent(event);
			}
		}
		
	}

	void flush() {
		for (auto& key : keys)
		{
			if (key->getLocking())
			{
				key->pressed = false;
			}
		}
	}

	void addExtension(FeelPollEventExtension* p_extension) {
		extensions.push_back(p_extension);
	}


	glm::vec3 getCameraKeyInput(bool guiCaptured);
	glm::vec2 getCameraMouseInput();


};