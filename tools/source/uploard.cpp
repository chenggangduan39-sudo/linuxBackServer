#include "public.h"
#include <unistd.h>
#include <stdio.h>
struct ConfigInfo
{
	int clienttype;          // 客户端类型，1-上传文件；2-下载文件，本程序固定填1。
	char ip[31];             // 服务端的IP地址。
	int port;                // 服务端的端口。
	char clientpath[256];    // 本地文件存放的根目录。 /data /data/aaa /data/bbb
	int ptype;               // 文件上传成功后本地文件的处理方式：1-删除文件；2-移动到备份目录。
	char clientpathbak[256]; // 文件成功上传后，本地文件备份的根目录，当ptype==2时有效。
	bool andchild;           // 是否上传clientpath目录下各级子目录的文件，true-是；false-否。
	char matchname[256];     // 待上传文件名的匹配规则，如"*.TXT,*.XML"。
	char srvpath[256];       // 服务端文件存放的根目录。/data1 /data1/aaa /data1/bbb
	int timetvl;             // 扫描本地目录文件的时间间隔（执行文件上传任务的时间间隔），单位：秒。
	int timeout;             // 进程心跳的超时时间。
	char pname[51];          // 进程名，建议用"tcpputfiles_后缀"的方式。
};
Client fclient;
ConfigInfo config;
std::string configFile;
bool activeTest();
bool clientConfiguration();
bool login();
bool uploardFile();
int main()
{
	bool is_sucess = clientConfiguration();
	if (is_sucess == false)
	{
		LogMessage("Client config failed");
		exit(-1);
	}
	bool is_init = fclient.clientInit(config.ip, config.port);
	if (is_init == false)
	{
		LogMessage("Client init failed");
		exit(-1);
	}
	bool is_login = login();
	if (is_login == false)
	{
		LogMessage("Login failed");
		exit(-1);
	}
	bool is_up = uploardFile();
	if (is_up == false)
		exit(-1);
	while (true)
	{
		bool is_active = activeTest();
		if (is_active == false)
		{
			LogMessage("Network disconnected");
			break;
		}
	}
	return 0;
}
bool activeTest()
{
	std::string message = "<activetest>ok</activetest>";
	int length = message.size();
	message.insert(0, (char*)&length, sizeof(length));
	bool is_send = fclient.send(message.data(), message.size());
	if (is_send == false)
		return false;
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));
	bool is_read = fclient.read(buffer, 2, 60);
	if (is_read == false)
		return false;
	return true;
}
bool clientConfiguration()
{
	std::ifstream ifs;
	ifs.open("/home/duanchenggang/projects/back_server/idc/ini/uploardcfg.xml", std::ios::in);
	bool is_open = ifs.is_open();
	if (is_open == false)
		return false;
	std::string line;
	while (getline(ifs, line))
	{
		configFile.append(line);
		line.clear();
	}
	std::cout << configFile << std::endl;
	std::string clienttype = getXMLValue(configFile, "clienttype");
	if (clienttype.empty())
		return false;
	config.clienttype = std::stoi(clienttype);
	std::string ip = getXMLValue(configFile, "ip");
	if (ip.empty())
		return false;
	strcpy(config.ip, ip.data());
	std::string port = getXMLValue(configFile, "port");
	if (port.empty())
		return false;
	config.port = std::stoi(port);
	std::string clientpath = getXMLValue(configFile, "clientpath");
	if (clientpath.empty())
		return false;
	strcpy(config.clientpath, clientpath.data());
	std::string ptype = getXMLValue(configFile, "ptype");
	if (ptype.empty())
		return false;
	config.ptype = std::stoi(ptype);
	std::string clientpathbak = getXMLValue(configFile, "clientpathbak");
	if (clientpathbak.empty())
		return false;
	strcpy(config.clientpathbak, clientpathbak.data());
	std::string andchild = getXMLValue(configFile, "andchild");
	if (andchild.empty())
		return false;
	config.andchild = (andchild == "true" || andchild == "1");
	std::string matchname = getXMLValue(configFile, "matchname");
	if (matchname.empty())
		return false;
	strcpy(config.matchname, matchname.data());
	std::string srvpath = getXMLValue(configFile, "srvpath");
	if (srvpath.empty())
		return false;
	strcpy(config.srvpath, srvpath.data());
	std::string timetvl = getXMLValue(configFile, "timetvl");
	if (timetvl.empty())
		return false;
	config.timetvl = std::stoi(timetvl);
	std::string timeout = getXMLValue(configFile, "timeout");
	if (timeout.empty())
		return false;
	config.timeout = std::stoi(timeout);
	std::string pname = getXMLValue(configFile, "pname");
	if (pname.empty())
		return false;
	strcpy(config.pname, pname.data());
	return true;
}
bool login()
{
	int length = configFile.size();
	configFile.insert(0, (char*)&length, sizeof(length));
	bool is_send = fclient.send(configFile.data(), configFile.size());
	if (is_send == false)
		return false;
	std::string buffer;
	buffer.resize(1024);
	int size = fclient.read(&buffer[0], sizeof("Login success") - 1, 10);
	buffer.resize(size);
	if (size == 0 || buffer != "Login success")
		return false;
	return true;
}
bool uploardFile()
{
	DirectoryScanner scanner;
	bool is_scan = scanner.scanDir(config.clientpath, config.matchname, 1000, config.andchild);
	if (is_scan == false)
	{
		LogMessage("Directory scan failed");
		return false;
	}
	while (scanner.readdir())
	{
		std::string filename = scanner.m_filename;
		std::string mtime = scanner.m_mtime;
		int size = scanner.m_filesize;
		std::string message =
		    sformat("<filename>%s</filename><size>%d</size><mtime>%s</mtime>", filename.data(), size, mtime.data());
		int length = message.size();
		message.insert(0, (char*)&length, sizeof(length));
		bool is_send = fclient.send(message.data(), message.size());
		if (is_send == false)
		{
			LogMessage("Send file information failed");
			return false;
		}
		std::string response;
		response.resize(2);
		int count = fclient.read(&response[0], 2, 10);
		if (count == 0)
		{
			LogMessage("Network error");
			return false;
		}
		else if (response != "ok")
			return false;
	}
	return true;
}