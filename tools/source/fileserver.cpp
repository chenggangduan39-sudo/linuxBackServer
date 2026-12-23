#include "public.h"
#include <unistd.h>
#include <sys/signal.h>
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
ConfigInfo config;
TcpServer server;
void uploardBusiness();
bool loginBusiness();
int main(int argc, char* argv[])
{
	if (argc != 3)
	{
		std::cout << "Usage: ./server <IP> <port>" << std::endl;
		exit(-1);
	}
	signal(SIGCHLD, SIG_IGN);
	bool is_init = server.tcpServerInit(argv[1], std::stoi(argv[2]));
	if (is_init == false)
	{
		LogMessage("Server init failed");
		exit(-1);
	}
	while (true)
	{
		bool is_accept = server.accept();
		if (is_accept == false)
		{
			LogMessage("Server accept client failed");
			break;
		}
		LogMessage("Accept client!");
		int pid = fork();
		if (pid > 0)
		{
			server.closeClient();
			continue;
		}
		bool is_login = loginBusiness();
		if (is_login == false)
		{
			LogMessage("Client login failed");
			exit(-1);
		}
		uploardBusiness();
		server.closeClient();
		exit(-1);
	}
	return 0;
}
void uploardBusiness()
{
	std::string message;
	while (true)
	{
		int length = 0;
		int size = server.read((char*)&length, 4, 10);
		if (size != 4)
		{
			LogMessage("Read client message failed");
			break;
		}
		if (length == 0 || length > 1024)
			break;
		message.resize(length);
		int readSize = server.read(&message[0], length, 10);
		if (readSize != length)
			break;
		if (message == "<activetest>ok</activetest>")
		{
			message.clear();
			bool is_send = server.send("ok", 2);
			if (is_send == false)
			{
				LogMessage("Send active response failed");
				break;
			}
		}
		else if (message.find("filename") != std::string::npos)
		{
			std::string filename = getXMLValue(message, "filename");
			int size = std::stoi(getXMLValue(message, "size"));
			std::string mtime = getXMLValue(message, "mtime");
			server.send("ok", 2);
			message.clear();
		}
	}
}
bool loginBusiness()
{
	int length = 0;
	std::string configFile;
	int size = server.read((char*)&length, sizeof(int), 10);
	if (size != 4)
		return false;
	configFile.resize(length);
	int readSize = server.read(&configFile[0], length, 10);
	if (readSize != length)
		return false;
	std::string clienttype = getXMLValue(configFile, "clienttype");
	if (clienttype.empty())
		return false;
	config.clienttype = std::stoi(clienttype);
	std::string clientpath = getXMLValue(configFile, "clientpath");
	if (clientpath.empty())
		return false;
	strcpy(config.clientpath, clientpath.data());
	std::string srvpath = getXMLValue(configFile, "srvpath");
	if (srvpath.empty())
		return false;
	strcpy(config.srvpath, srvpath.data());
	std::string response = "Login success";
	bool is_send = server.send(&response[0], response.size());
	return is_send;
}