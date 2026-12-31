
#if defined (_WIN32)
	#define NOMINMAX 
	#include <Windows.h>
#endif

#if defined (_WIN32)
	#define VK_USE_PLATFORM_WIN32_KHR
#endif

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include <atomic>
#include <vector>

#include <memory>

#include <stdexcept>

struct SDLStats {

	int windowWidth;
	int windowHeight;

	bool windowGrabed = false;
	bool windowFullscreen = false;

	bool framebufferResized = false;

	SDL_Window* window;

};

struct FolderDialogContext {
	std::atomic<bool> done{false};
	std::vector<std::string> selectedPaths;
};

class MonsterSDL {

	static void SDLCALL FolderCallback(void* userdata, const char* const* filelist, int filter) {
		auto* ctx = static_cast<FolderDialogContext*>(userdata);

		if (filelist)
		{
			for (size_t i = 0; filelist[i] != nullptr; i++)
			{
				ctx->selectedPaths.emplace_back(filelist[i]);
			}
		}

		ctx->done.store(true, std::memory_order_release);
	}

public:

	std::unique_ptr<SDLStats> sdlStats = std::make_unique<SDLStats>();

	void InitSDLWindow(uint16_t windowHeight, uint16_t windowWidth);

	void frameBufferResized();

	void windowGrab(bool state);

	std::vector<std::string> openFolderDialog(const char* defaultLocation = nullptr, bool allowMulti = false);

	void ShutdownSDL();

};