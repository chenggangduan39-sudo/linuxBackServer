#include "public.h"
#include <unistd.h>
#include <sys/signal.h>
TcpServer server;
void uploardBusiness();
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
		uploardBusiness();
		server.closeClient();
		exit(-1);
	}
	return 0;
}
void uploardBusiness()
{
	while (true)
	{
		char buffer[1024];
		memset(buffer, 0, sizeof(buffer));
		int size = server.read(buffer, 1024, 60);
		if (size == 0)
		{
			LogMessage("Read client message failed");
			break;
		}
		std::string message = buffer;
		if (message == "<activetest>ok</activetest>")
		{
			bool is_send = server.send("ok", 2);
			if (is_send == false)
			{
				LogMessage("Send active response failed");
				break;
			}
		}
	}
}