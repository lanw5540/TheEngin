#pragma once

namespace homer {
	
	class ILogger {
	public:
		virtual ~ILogger() = default;
		virtual void Log(const char* message) = 0;
		virtual void Warning(const char* message) = 0;
		virtual void Error(const char* message) = 0;
	protected:
		
		friend class Engine;
		virtual bool Init() = 0;
		virtual void Shutdown() = 0;
	};
}