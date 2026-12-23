#pragma once
#include <string.h>
#include <sys/sem.h>
#include <arpa/inet.h>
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
std::string getXMLValue(std::string& xml, const std::string& tag);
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
	buffer.resize(length);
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
	int m_pos;

private:
	bool scan(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep);

public:
	// /project/public/_public.h
	std::string m_dirname;   // 目录名，例如：/project/public
	std::string m_filename;  // 文件名，不包括目录名，例如：_public.h
	std::string m_ffilename; // 绝对路径的文件，例如：/project/public/_public.h
	int m_filesize;          // 文件的大小，单位：字节。
	std::string m_mtime;     // 文件最后一次被修改的时间，即stat结构体的st_mtime成员。
	std::string m_ctime;     // 文件生成的时间，即stat结构体的st_ctime成员。
	std::string m_atime;     // 文件最后一次被访问的时间，即stat结构体的st_atime成员。

public:
	bool scanDir(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep);
	bool readdir();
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
#define HEARTLISTSIZE 10
#define HEARTLISTKEY 0x1000
class HeartBeatMonitor
{
private:
	int m_size;
	int m_shmid;
	void* m_shmptr;
	std::unordered_map<pid_t, int> m_processList;

public:
	HeartBeatMonitor();
	void registerHeart(char* name, time_t heartRate);
	void beat();
	~HeartBeatMonitor();
};
union semun
{
	int val;
	struct semid_ds* buf;
	unsigned short* array;
};
#define SEMAPHOREKEY 0x1001
class Semaphore
{
private:
	key_t m_key;
	int m_semid;

public:
	Semaphore(int value = 1);
	bool wait();
	bool signal();
	bool semaphoreRemove();
	~Semaphore() = default;
};
class TcpServer
{
private:
	int m_serverFd;
	char m_ip[32];
	int m_port;
	sockaddr_in m_clientaddr;
	int m_clientFd;

public:
	TcpServer();
	bool tcpServerInit(char* ip, int port);
	bool accept();
	int read(char* buffer, int size, int timeout = -1);
	bool send(char* buffer, int size);
	void closeClient();
	~TcpServer();
};
class Client
{
private:
	int m_clientFd;
	char m_ip[32];
	int m_port;

public:
	Client();
	bool clientInit(char* ip, int port);
	bool send(const char* buffer, int size);
	int read(char* buffer, int size, int timeout = -1);
	void close();
	~Client();
};
