#include "public.h"
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <utime.h>
#include <dirent.h>
#include <sys/shm.h>
#include <iostream>
#include <sys/socket.h>
#include <sys/epoll.h>
char* deleteLeftChar(char* str, char target)
{
	if (str == nullptr)
		return nullptr;
	size_t length = strlen(str);
	for (int i = 0; i < length; i++)
	{
		if (str[i] != target)
		{
			memmove(str, str + i, length - i + 1);
			return str;
		}
	}
	str[0] = '\0';
	return str;
}
std::string& deleteLeftChar(std::string& str, char target)
{
	size_t pos = str.find_first_not_of(target);
	str.erase(0, pos);
	return str;
}
char* deleteRightChar(char* str, char target)
{
	if (str == nullptr)
		return nullptr;
	size_t length = strlen(str);
	if (length == 0)
		return str;
	for (size_t i = length - 1; i > 0; i--)
	{
		if (str[i] != target)
		{
			str[i + 1] = '\0';
			return str;
		}
	}
	if (str[0] == target)
		str[0] = '\0';
	else
		str[1] = '\0';
	return str;
}
std::string& deleteRightChar(std::string& str, char target)
{
	size_t pos = str.find_last_not_of(target);
	if (pos == std::string::npos)
		str.clear();
	else
		str.erase(pos + 1);
	return str;
}
char* deleteLeftRightChar(char* str, char target)
{
	if (str == nullptr)
		return nullptr;
	size_t length = strlen(str);
	if (length == 0)
		return str;
	int lpos = 0;
	int rpos = length - 1;
	char* left = str;
	char* right = str + rpos;
	while (lpos < length && *left == target)
	{
		left++;
		lpos++;
	}
	while (rpos >= 0 && *right == target)
	{
		right--;
		rpos--;
	}
	if (lpos > rpos)
	{
		str[0] = '\0';
		return str;
	}
	memmove(str, left, rpos - lpos + 1);
	str[rpos - lpos + 1] = '\0';
	return str;
}
std::string& deleteLeftRightChar(std::string& str, char target)
{
	size_t lpos = str.find_first_not_of(target);
	str.erase(0, lpos);
	size_t rpos = str.find_last_not_of(target);
	if (rpos == std::string::npos)
		str.clear();
	else
		str.erase(rpos + 1);
	return str;
}
char* toUpper(char* str)
{
	size_t length = strlen(str);
	for (int i = 0; i < length; i++)
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			str[i] -= 32;
	}
	return str;
}
std::string& toUpper(std::string& str)
{
	for (auto& chr : str)
	{
		if (chr >= 'a' && chr <= 'z')
			chr -= 32;
	}
	return str;
}
char* toLower(char* str)
{
	size_t length = strlen(str);
	for (int i = 0; i < length; i++)
	{
		if (str[i] >= 'A' && str[i] <= 'Z')
			str[i] += 32;
	}
	return str;
}
std::string& toLower(std::string& str)
{
	for (auto& chr : str)
	{
		if (chr >= 'A' && chr <= 'Z')
			chr += 32;
	}
	return str;
}
std::string& replace(std::string& str, std::string target, std::string source, bool isAll)
{
	if (str.size() == 0 || target.size() == 0)
		return str;
	size_t size = source.size();
	size_t length = target.size();
	size_t pos = 0;
	while (pos < str.size())
	{
		size_t res = str.find(target, pos);
		if (res == std::string::npos)
			break;
		str.replace(res, length, source);
		if (isAll == false)
			break;
		pos = res + size;
	}
	return str;
}
void pickNumber(const std::string& source, std::string& destination, bool hasSign, bool hasDot)
{
	for (auto chr : source)
	{
		if (isdigit(chr))
			destination.push_back(chr);
		else if (hasSign == true && (chr == '+' || chr == '-'))
			destination.push_back(chr);
		else if (hasDot == true && chr == '.')
			destination.push_back(chr);
	}
}
std::string getXMLValue(std::string& xml, const std::string& tag)
{
	std::string value;
	std::string startTag = "<" + tag + ">";
	std::string endTag = "</" + tag + ">";
	size_t start = xml.find(startTag);
	if (start == std::string::npos)
		return value;
	start += startTag.size();
	size_t end = xml.find(endTag, start);
	if (end == std::string::npos)
		return value;
	value = xml.substr(start, end - start);
	return value;
}
void StringSplitter::split(const std::string& str, const std::string delimiter)
{
	if (fields.size() != 0)
		fields.clear();
	if (delimiter.empty())
		return;
	size_t pos = 0;
	size_t start = 0;
	while (start <= str.size())
	{
		pos = str.find(delimiter, start);
		std::string field = str.substr(start, pos - start);
		fields.push_back(field);
		if (pos != std::string::npos)
			start = pos + delimiter.size();
		else
			break;
	}
}
const std::string& StringSplitter::operator[](int i)
{
	return fields[i];
}
int StringSplitter::size()
{
	return fields.size();
}
std::string timeToString(time_t timePoint, const std::string& fmt)
{
	std::string time;
	tm localTime;
	localtime_r(&timePoint, &localTime);
	int year = localTime.tm_year + 1900;
	int month = localTime.tm_mon + 1;
	int day = localTime.tm_mday;
	int hour = localTime.tm_hour;
	int minute = localTime.tm_min;
	int second = localTime.tm_sec;
	if (fmt == "" || fmt == "yyyy-mm-dd hh:mi:ss")
		time = sformat("%04d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
	else if (fmt == "yyyymmddhhmiss")
	{
		time = sformat("%04d%02d%02d%02d%02d%02d", year, month, day, hour, minute, second);
	}
	return time;
}
std::string getTime(const std::string& fmt, int offsetSeconds)
{
	time_t now = time(nullptr);
	time_t timePoint = now + offsetSeconds;
	std::string res = timeToString(timePoint, fmt);
	return res;
}
time_t stringToTime(const std::string& textTime)
{
	std::string destination;
	pickNumber(textTime, destination, false, false);
	if (destination.size() != 14)
		return -1;
	std::vector<std::string> timeElements;
	int ptr = 0;
	for (int i = 0; i < 6; i++)
	{
		std::string timeElement;
		if (i == 0)
		{
			timeElement = destination.substr(ptr, 4);
			ptr += 4;
		}
		else
		{
			timeElement = destination.substr(ptr, 2);
			ptr += 2;
		}
		timeElements.push_back(timeElement);
	}
	tm timePoint;
	timePoint.tm_isdst = 0;
	timePoint.tm_year = std::stoi(timeElements[0]) - 1900;
	timePoint.tm_mon = std::stoi(timeElements[1]) - 1;
	timePoint.tm_mday = std::stoi(timeElements[2]);
	timePoint.tm_hour = std::stoi(timeElements[3]);
	timePoint.tm_min = std::stoi(timeElements[4]);
	timePoint.tm_sec = std::stoi(timeElements[5]);
	time_t time = mktime(&timePoint);
	return time;
}
std::string calculateTime(const std::string& textTime, int offsetSeconds, const std::string& fmt)
{
	std::string time;
	time_t timePoint = stringToTime(textTime);
	if (timePoint == -1)
		return time;
	time_t newTime = timePoint + offsetSeconds;
	time = timeToString(newTime, fmt);
	return time;
}
Stopwatch::Stopwatch()
{
	start();
}
void Stopwatch::start()
{
	gettimeofday(&startTime, nullptr);
}
double Stopwatch::elapsed()
{
	gettimeofday(&endTime, nullptr);
	double startPoint = startTime.tv_sec * 1000000 + startTime.tv_usec;
	double endPoint = endTime.tv_sec * 1000000 + endTime.tv_usec;
	double elapsed = (endPoint - startPoint) / 1000000;
	start();
	return elapsed;
}
bool createDirectory(const std::string& pathName, bool isFileName)
{
	if (access(pathName.c_str(), F_OK) == 0)
		return true;
	int pos = 1;
	std::string subDir;
	while (subDir != pathName)
	{
		size_t next = pathName.find('/', pos);
		if (next == std::string::npos && isFileName == true)
			return true;
		subDir += pathName.substr(pos - 1, next - pos + 1);
		if (access(subDir.c_str(), F_OK) != 0)
		{
			int res = mkdir(subDir.c_str(), 0755);
			if (res == -1)
				return false;
		}
		pos = next + 1;
	}
	return true;
}
bool renameFile(const std::string& srcFile, const std::string& dstFile)
{
	if (access(srcFile.c_str(), F_OK) != 0)
		return false;
	if (createDirectory(dstFile, true) == false)
		return false;
	if (rename(srcFile.c_str(), dstFile.c_str()) == 0)
		return true;
	else
		return false;
}
off_t getFileSize(const std::string& fileName)
{
	struct stat st;
	int res = stat(fileName.c_str(), &st);
	if (res == -1)
		return -1;
	return st.st_size;
}
std::string getFileModificationTime(const std::string& fileName, const std::string& fmt)
{
	std::string time;
	struct stat st;
	int res = stat(fileName.c_str(), &st);
	if (res == -1)
		return time;
	time = timeToString(st.st_mtime, fmt);
	return time;
}
bool setFileModificationTime(const std::string& fileName, const std::string& time)
{
	utimbuf mtime;
	time_t dstTime = stringToTime(time);
	if (dstTime == -1)
		return false;
	mtime.actime = dstTime;
	mtime.modtime = dstTime;
	int res = utime(fileName.c_str(), &mtime);
	if (res == 0)
		return true;
	else
		return false;
}
bool copyFile(const std::string& srcFileName, const std::string& dstFileName)
{
	if (srcFileName == dstFileName)
		return true;
	std::ifstream ifs;
	std::ofstream ofs;
	ifs.open(srcFileName, std::ios::binary | std::ios::in);
	if (ifs.is_open() == false)
		return false;
	std::string buffer;
	buffer.resize(1024);
	ofs.open(dstFileName, std::ios::binary | std::ios::out);
	if (ofs.is_open() == false)
	{
		bool res = createDirectory(dstFileName, true);
		if (res == false)
			return false;
		ofs.open(dstFileName, std::ios::binary | std::ios::out);
	}
	while (true)
	{
		ifs.read(&buffer[0], 1024);
		std::streamsize count = ifs.gcount();
		if (count == 0)
			break;
		ofs.write(&buffer[0], count);
	}
	ifs.close();
	ofs.close();
	std::string mtime = getTime();
	setFileModificationTime(dstFileName, mtime);
	return true;
}
bool matchstr(const std::string& str, const std::string& rules)
{
	if (rules.length() == 0)
		return false;
	if (rules == "*")
		return true;
	int ii, jj;
	int pos1, pos2;
	StringSplitter cmdstr, cmdsubstr;
	std::string filename = str;
	std::string matchstr = rules;
	toUpper(filename);
	toUpper(matchstr);
	cmdstr.split(matchstr, ",");
	for (ii = 0; ii < cmdstr.size(); ii++)
	{
		if (cmdstr[ii].empty() == true)
			continue;
		pos1 = pos2 = 0;
		cmdsubstr.split(cmdstr[ii], "*");
		for (jj = 0; jj < cmdsubstr.size(); jj++)
		{
			if (jj == 0)
				if (filename.substr(0, cmdsubstr[jj].length()) != cmdsubstr[jj])
					break;
			if (jj == cmdsubstr.size() - 1)
				if (filename.find(cmdsubstr[jj], filename.length() - cmdsubstr[jj].length()) == std::string::npos)
					break;
			pos2 = filename.find(cmdsubstr[jj], pos1);
			if (pos2 == std::string::npos)
				break;
			pos1 = pos2 + cmdsubstr[jj].length();
		}
		if (jj == cmdsubstr.size())
			return true;
	}
	return false;
}
bool DirectoryScanner::scanDir(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep)
{
	m_pos = 0;
	if (m_fileList.size() > 0)
		m_fileList.clear();
	bool is_success = scan(pathName, rules, maxFileCount, isDeep);
	return is_success;
}
bool DirectoryScanner::scan(const std::string& pathName, const std::string& rules, int maxFileCount, bool isDeep)
{
	DIR* dirp = opendir(pathName.data());
	if (dirp == nullptr)
		return false;
	while (true)
	{
		if (m_fileList.size() >= maxFileCount)
			break;
		dirent* res = ::readdir(dirp);
		if (res == nullptr)
			break;
		std::string name = res->d_name;
		if (matchstr(name, ".*") == true)
			continue;
		if (res->d_type == DT_REG && matchstr(name, rules) == false)
			continue;
		else if (res->d_type == DT_REG && matchstr(name, rules) == true && m_fileList.size() < maxFileCount)
		{
			std::string info = pathName + "/" + name;
			m_fileList.push_back(info);
		}
		if (res->d_type == DT_DIR && isDeep == true)
		{
			std::string subPathName = pathName + "/" + name;
			scan(subPathName.data(), rules, maxFileCount, isDeep);
		}
	}
	closedir(dirp);
	return true;
}
// // /project/public/_public.h
// 	std::string m_dirname;   // 目录名，例如：/project/public
// 	std::string m_filename;  // 文件名，不包括目录名，例如：_public.h
// 	std::string m_ffilename; // 绝对路径的文件，例如：/project/public/_public.h
// 	int m_filesize;          // 文件的大小，单位：字节。
// 	std::string m_mtime;     // 文件最后一次被修改的时间，即stat结构体的st_mtime成员。
// 	std::string m_ctime;     // 文件生成的时间，即stat结构体的st_ctime成员。
// 	std::string m_atime;     // 文件最后一次被访问的时间，即stat结构体的st_atime成员。
bool DirectoryScanner::readdir()
{
	if (m_pos >= m_fileList.size())
		return false;
	struct stat st;
	stat(m_fileList[m_pos].data(), &st);
	StringSplitter splitter;
	splitter.split(m_fileList[m_pos], "/");
	int size = splitter.size();
	for (int i = 0; i < size - 1; i++)
		m_dirname += splitter[i];
	m_filename = splitter[size - 1];
	m_ffilename = m_fileList[m_pos];
	m_filesize = st.st_size;
	m_mtime = timeToString(st.st_mtime, "yyyymmddhhmiss");
	m_ctime = timeToString(st.st_ctime, "yyyymmddhhmiss");
	m_atime = timeToString(st.st_atime, "yyyymmddhhmiss");
	m_pos += 1;
	return true;
}
void DirectoryScanner::printFileInfo()
{
	if (m_fileList.size() == 0)
		return;
	for (auto& info : m_fileList)
		std::cout << info << std::endl;
}
bool FileWritter::open(const std::string& fileName, std::ios::ios_base::openmode mode)
{
	m_fileName = fileName;
	m_tempFileName = fileName + ".tmp";
	if (createDirectory(m_tempFileName, true) == false)
		return false;
	ofs.open(m_tempFileName, mode);
	bool res = ofs.is_open();
	if (res == false)
		remove(m_tempFileName.data());
	return res;
}
void FileWritter::writeBinary(const std::string& context)
{
	ofs.write(context.data(), context.size());
}
FileWritter& FileWritter::operator<<(const std::string& context)
{
	ofs << context;
	return *this;
}
void FileWritter::close()
{
	ofs.close();
	renameFile(m_tempFileName, m_fileName);
}
bool FileReader::open(const std::string& fileName, std::ios::ios_base::openmode mode)
{
	ifs.open(fileName, mode);
	if (ifs.is_open() == false)
		return false;
	m_fileName = fileName;
	return true;
};
bool FileReader::readText(std::string& container)
{
	char buffer[1024] = {0};
	while (ifs.getline(buffer, sizeof(buffer)))
		container += buffer;
	return ifs.good();
}
FileReader& FileReader::operator>>(std::string& container)
{
	ifs >> container;
	return *this;
}
void FileReader::close()
{
	ifs.close();
}
HeartBeatMonitor::HeartBeatMonitor()
{
	m_size = HEARTLISTSIZE;
	int shmid = shmget(HEARTLISTKEY, sizeof(HeartInfo) * HEARTLISTSIZE, 0600 | IPC_CREAT);
	m_shmid = shmid;
	void* shmptr = shmat(shmid, nullptr, 0);
	m_shmptr = shmptr;
}
void HeartBeatMonitor::registerHeart(char* name, time_t heartRate)
{
	pid_t pid = getpid();
	if (m_processList.find(pid) != m_processList.end())
		return;
	HeartInfo* heart = (HeartInfo*)m_shmptr;
	Semaphore sema;
	for (int i = 0; i < m_size; i++)
	{
		sema.wait();
		if (heart[i].PID == 0)
		{
			heart[i].PID = pid;
			strcpy(heart[i].name, name);
			heart[i].heartRate = heartRate;
			heart[i].heartbeat = time(nullptr);
			sema.signal();
			m_processList.insert({pid, i});
			return;
		}
		sema.signal();
	}
}
void HeartBeatMonitor::beat()
{
	pid_t pid = getpid();
	auto it = m_processList.find(pid);
	if (it == m_processList.end())
		return;
	int pos = it->second;
	HeartInfo* heart = (HeartInfo*)m_shmptr;
	Semaphore sema;
	sema.wait();
	heart[pos].heartbeat = time(nullptr);
	sema.signal();
}
HeartBeatMonitor::~HeartBeatMonitor()
{
	pid_t pid = getpid();
	Semaphore sema;
	auto it = m_processList.find(pid);
	if (it != m_processList.end())
	{
		HeartInfo* heart = (HeartInfo*)m_shmptr;
		int pos = m_processList[pid];
		sema.wait();
		memset(heart + pos, 0, sizeof(HeartInfo));
		sema.signal();
	}
	shmdt(m_shmptr);
}
Semaphore::Semaphore(int value)
{
	m_key = SEMAPHOREKEY;
	int semid = semget(SEMAPHOREKEY, 1, 0600 | IPC_CREAT | IPC_EXCL);
	if (semid == -1)
	{
		m_semid = semget(m_key, 1, 0600);
		return;
	}
	m_semid = semid;
	semun seminfo;
	seminfo.val = value;
	semctl(m_semid, 0, SETVAL, seminfo);
}
bool Semaphore::wait()
{
	bool res = false;
	sembuf semarg;
	semarg.sem_flg = SEM_UNDO;
	semarg.sem_num = 0;
	semarg.sem_op = -1;
	int ret = semop(m_semid, &semarg, 1);
	if (ret == 0)
		res = true;
	return res;
}
bool Semaphore::signal()
{
	bool res = false;
	sembuf semarg;
	semarg.sem_flg = SEM_UNDO;
	semarg.sem_num = 0;
	semarg.sem_op = 1;
	int ret = semop(m_semid, &semarg, 1);
	if (ret == 0)
		res = true;
	return res;
}
bool Semaphore::semaphoreRemove()
{
	if (m_semid == -1)
		return false;
	int res = semctl(m_semid, 0, IPC_RMID);
	if (res == 0)
	{
		m_semid = -1;
		return true;
	}
	else
		return false;
}
TcpServer::TcpServer() : m_serverFd(-1), m_clientFd(-1)
{
}
bool TcpServer::tcpServerInit(char* ip, int port)
{
	m_serverFd = socket(AF_INET, SOCK_STREAM, 0);
	if (m_serverFd == -1)
		return false;
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = inet_addr(ip);
	address.sin_port = htons(port);
	int is_bind = bind(m_serverFd, (sockaddr*)&address, sizeof(address));
	if (is_bind == -1)
		return false;
	int is_listen = listen(m_serverFd, 128);
	if (is_listen == -1)
		return false;
	return true;
}
bool TcpServer::accept()
{
	sockaddr_in address;
	socklen_t length = 0;
	int cfd = ::accept(m_serverFd, (sockaddr*)&address, &length);
	if (cfd == -1)
		return false;
	m_clientaddr = address;
	m_clientFd = cfd;
	return true;
}
int TcpServer::read(char* buffer, int size, int timeout)
{
	double remain = timeout;
	int epfd = epoll_create(1);
	epoll_event ev;
	ev.data.fd = m_clientFd;
	ev.events = EPOLLIN;
	epoll_ctl(epfd, EPOLL_CTL_ADD, m_clientFd, &ev);
	int already = 0;
	int total = 0;
	char* ptr = buffer;
	Stopwatch watch;
	while (true)
	{
		if (remain != -1)
			remain -= watch.elapsed();
		if (remain <= 0 && remain != -1)
			break;
		int count = epoll_wait(epfd, &ev, 1, remain * 1000);
		if (count == 1)
		{
			already = ::read(m_clientFd, ptr, size);
			if (already <= 0)
				break;
			else if (already == size)
			{
				total += already;
				break;
			}
			total += already;
			size -= already;
			ptr += already;
		}
		else
			break;
	}
	epoll_ctl(epfd, EPOLL_CTL_DEL, m_clientFd, &ev);
	close(epfd);
	return total;
}
bool TcpServer::send(char* buffer, int size)
{
	char* ptr = buffer;
	int already = 0;
	while (size > 0)
	{
		already = ::send(m_clientFd, ptr, size, 0);
		if (already < 0 && errno == EINTR)
			continue;
		if (already <= 0)
			return false;
		ptr += already;
		size -= already;
	}
	return true;
}
void TcpServer::closeClient()
{
	if (m_clientFd < 0)
		return;
	::close(m_clientFd);
}
TcpServer::~TcpServer()
{
	close(m_serverFd);
	closeClient();
}
Client::Client() : m_clientFd(-1)
{
}
bool Client::clientInit(char* ip, int port)
{
	m_clientFd = socket(AF_INET, SOCK_STREAM, 0);
	if (m_clientFd == -1)
		return false;
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = inet_addr(ip);
	address.sin_port = htons(port);
	int is_conn = connect(m_clientFd, (sockaddr*)&address, sizeof(address));
	if (is_conn == -1)
		return false;
	return true;
}
bool Client::send(const char* buffer, int size)
{
	const char* ptr = buffer;
	int already = 0;
	while (size > 0)
	{
		already = ::send(m_clientFd, ptr, size, 0);
		if (already < 0 && errno == EINTR)
			continue;
		if (already <= 0)
			return false;
		ptr += already;
		size -= already;
	}
	return true;
}
int Client::read(char* buffer, int size, int timeout)
{
	double remain = timeout;
	int epfd = epoll_create(1);
	epoll_event ev;
	ev.data.fd = m_clientFd;
	ev.events = EPOLLIN;
	epoll_ctl(epfd, EPOLL_CTL_ADD, m_clientFd, &ev);
	int already = 0;
	int total = 0;
	char* ptr = buffer;
	Stopwatch watch;
	while (true)
	{
		if (remain != -1)
			remain -= watch.elapsed();
		if (remain <= 0 && remain != -1)
			break;
		int count = epoll_wait(epfd, &ev, 1, remain * 1000);
		if (count == 1)
		{
			already = ::read(m_clientFd, ptr, size);
			if (already <= 0)
				break;
			else if (already == size)
			{
				total += already;
				break;
			}
			total += already;
			size -= already;
			ptr += already;
		}
		else
			break;
	}
	epoll_ctl(epfd, EPOLL_CTL_DEL, m_clientFd, &ev);
	::close(epfd);
	return total;
}
void Client::close()
{
	if (m_clientFd < 0)
		return;
	::close(m_clientFd);
}
Client::~Client()
{
	close();
}
