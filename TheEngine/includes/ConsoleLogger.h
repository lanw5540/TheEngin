#pragma once
#include "ILogger.h"

namespace homer {
	
	class ConsoleLogger final : public ILogger {
	public:
		virtual ~ConsoleLogger() = default;
		virtual void Log(const char* message) override;
		virtual void Warning(const char* message) override;
		virtual void Error(const char* message) override;
	protected:
		virtual bool Init() override;
		virtual void Shutdown() override;
	private:
		
		void* m_console = nullptr;
		bool m_isOpen = false;
	};
}