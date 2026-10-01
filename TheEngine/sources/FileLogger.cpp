#include "FileLogger.h"

homer::FileLogger::FileLogger(const char* filename): 
	m_filename(filename) {

}


void homer::FileLogger::Log(const char* message){
	Write("LOG: ", message);
}

void homer::FileLogger::Warning(const char* message){
	Write("WARNING: ", message);
}

void homer::FileLogger::Error(const char* message){
	Write("ERROR: ", message);
}

bool homer::FileLogger::Init(){

	if (m_file.is_open()) {
		return true;
	}
	m_file.open(m_filename, std::ios::out | std::ios::trunc);
	return m_file.is_open();
}

void homer::FileLogger::Shutdown(){
	if (m_file.is_open()) {
		m_file.close();
	}
}

void homer::FileLogger::Write(const char* level, const char* message){
	if (!m_file.is_open()) {
		return;
	}
	m_file << level << message << std::endl;
}
