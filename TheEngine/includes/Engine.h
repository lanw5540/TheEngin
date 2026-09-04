struct SDL_Window;
struct SDL_Renderer;
namespace homer {

	class Engine final{
	public: 
		bool Init(const char* title, int w, int h);
		void Start();
	private:
		void ProcessInput();
		void Update(float dt);
		void Render();
		void ShutDown();
		void Exit();
	private:
		bool m_IsRunning = false;
		bool m_IsInit = false;
		SDL_Renderer* _renderer;
		SDL_Window* _window;
	};
}