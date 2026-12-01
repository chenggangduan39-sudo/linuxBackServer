#pragma once
#include <string.h>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <unordered_map>
char* deleteLeftChar(char* str, char target = ' ');
std::string& deleteLeftChar(std::string& str, char target = ' ');
char* deleteRightChar(char* str, char target = ' ');
std::string& deleteRightChar(std::string& str, char target = ' ');
char* deleteLeftRightChar(char* str, char target = ' ');
std::string& deleteLeftRightChar(std::string& str, char target = ' ');
char* toUpper(char* str);
std::string& toUpper(std::string& str);
char* toLower(char* str);
std::string& toLower(std::string& str);
std::string& replace(std::string& str, std::string target, std::string source, bool isAll = false);
void pickNumber(std::string& source, std::string& destination, bool hasSign, bool hasDot);
class StringSplitter
{
private:
	std::vector<std::string> fields;

public:
	void split(const std::string& str, const std::string delimiter);
	const std::string& operator[](int i);
	int size();
};
template <typename... Args>
std::string sformat(const char* fmt, Args... args)
{
	std::string buffer;
	int length = snprintf(nullptr, 0, fmt, args...);
	if (length < 0)
		return buffer;
	buffer.resize(length + 1);
	snprintf(&buffer[0], length + 1, fmt, args...);
	return buffer;
}
std::string timeToString(time_t timePoint, const std::string& fmt);
std::string getTime(const std::string& fmt = "", int offsetSeconds = 0);
time_t stringToTime(const std::string& textTime);
std::string calculateTime(const std::string& textTime, int offsetSeconds, const std::string& fmt = "");
class Stopwatch
{
private:
	timeval startTime;
	timeval endTime;

public:
	Stopwatch();
	void start();
	double elapsed();
};
bool createDirectory(const std::string& pathname, bool isFileName);
bool renameFile(const std::string& srcFile, const std::string& dstFile);
off_t getFileSize(const std::string& fileName);
std::string getFileModificationTime(const std::string& fileName, const std::string& fmt = "");
bool setFileModificationTime(const std::string& fileName, const std::string& time);
bool copyFile(const std::string& srcFileName, const std::string& dstFileName);
bool matchstr(const std::string& str, const std::string& rules);
void scanDir(const std::string& pathName);
class DirectoryScanner
{
private:
	std::vector<std::string> m_fileList;

private:
	void scan(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep);

public:
	void scanDir(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep);
	void printFileInfo();
};
class FileWritter
{
private:
	std::ofstream ofs;
	std::string m_fileName;
	std::string m_tempFileName;

public:
	bool open(const std::string& fileName, std::ios::ios_base::openmode mode = std::ios::out);
	template <typename... Args>
	void writeText(const char* fmt, Args... args)
	{
		std::string context = sformat(fmt, args...);
		ofs << context;
	}
	void writeBinary(const std::string& context);
	FileWritter& operator<<(const std::string& context);
	void close();
};
class FileReader
{
private:
	std::ifstream ifs;
	std::string m_fileName;

public:
	bool open(const std::string& fileName, std::ios::ios_base::openmode mode = std::ios::in);
	bool readText(std::string& container);
	FileReader& operator>>(std::string& container);
	void close();
};
template <typename... Args>
void LogMessage(char format[], Args... args)
{
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));
	snprintf(buffer, sizeof(buffer), format, args...);
	std::cout << buffer << std::endl;
}
struct HeartInfo
{
	pid_t PID;
	char name[32];
	time_t heartRate;
	time_t heartbeat;
};
class HeartBeatMonitor
{
private:
	int m_size;
	int m_shmid;
	void* m_shmptr;
	std::unordered_map<pid_t, int> m_processList;

public:
	HeartBeatMonitor(int size = 10);
	void registerHeart(char* name, time_t heartRate);
	void beat();
	~HeartBeatMonitor();
};
