#pragma once
#include "ILogger.h"
#include <fstream>

namespace homer {

	class FileLogger final : public ILogger {
	public:
		FileLogger(const char* filename);
		virtual ~FileLogger() = default;
		virtual void Log(const char* message) override;
		virtual void Warning(const char* message) override;
		virtual void Error(const char* message) override;
	protected:
		virtual bool Init() override;
		virtual void Shutdown() override;
	private:
		void Write(const char* level, const char* message);
	private:
		const char* m_filename;
		std::ofstream m_file;
	};
}