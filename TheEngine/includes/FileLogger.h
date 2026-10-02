#pragma once
#include "ILogger.h"
#include <fstream>

namespace homer {

	class FileLogger final : public ILogger {
	public:
		FileLogger(const char* filename);
		virtual ~FileLogger() = default;
		/// <summary>
		/// log les messages dans le fichier de log
		/// </summary>
		/// <param name="message"></param>
		virtual void Log(const char* message) override;
		/// <summary>
		///	Affiche les messages d'avertissement dans la console ou le fichier de log
		/// </summary>
		/// <param name="message"></param>
		virtual void Warning(const char* message) override;
		/// <summary>
		///	Affiche les messages d'erreur dans le fichier ou la console de log
		/// </summary>
		/// <param name="message"></param>
		virtual void Error(const char* message) override;
	protected:
		virtual bool Init() override;
		virtual void Shutdown() override;
	private:
		/// <summary>
		/// Ecrit le message dans le fichier de log avec le niveau de log spécifié
		/// </summary>
		/// <param name="level"></param>
		/// <param name="message"></param>
		void Write(const char* level, const char* message);
	private:
		const char* m_filename;
		std::ofstream m_file;
	};
}