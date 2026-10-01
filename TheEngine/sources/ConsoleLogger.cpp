#include "ConsoleLogger.h"

#include <cstdio>
#include <iostream>

#define WIN32_LEAN_AND_MEAN
#define VC_EXTRALEAN
#define NOMINMAX
#include <Windows.h>

static const WORD COLOR_WHITE = 7;
static const WORD COLOR_YELLOW = 14;
static const WORD COLOR_RED = 12;

bool homer::ConsoleLogger::Init() {

	if (m_isOpen) {
		return true;
	}

	if (AllocConsole() == FALSE) {
		return false;
	}

	
	FILE* _stream = nullptr;
	if (freopen_s(&_stream, "CONOUT$", "w", stdout) != 0) {
		FreeConsole();
		return false;
	}

	m_console = GetStdHandle(STD_OUTPUT_HANDLE);
	m_isOpen = true;
	return true;
}

void homer::ConsoleLogger::Shutdown() {
	if (!m_isOpen) {
		return;
	}
	FreeConsole();
	m_console = nullptr;
	m_isOpen = false;
}

void homer::ConsoleLogger::Log(const char* message) {
	SetConsoleTextAttribute(static_cast<HANDLE>(m_console), COLOR_WHITE);
	std::cout << "LOG: " << message << std::endl;
}

void homer::ConsoleLogger::Warning(const char* message) {
	SetConsoleTextAttribute(static_cast<HANDLE>(m_console), COLOR_YELLOW);
	std::cout << "WARNING: " << message << std::endl;
}

void homer::ConsoleLogger::Error(const char* message) {
	SetConsoleTextAttribute(static_cast<HANDLE>(m_console), COLOR_RED);
	std::cout << "ERROR: " << message << std::endl;
}