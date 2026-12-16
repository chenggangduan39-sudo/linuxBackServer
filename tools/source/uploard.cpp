#include "public.h"
#include <unistd.h>
Client fclient;
bool activeTest();
int main(int argc, char* argv[])
{
	if (argc != 4)
	{
		std::cout << "Usage: ./fileclient <IP> <port> <filename>" << std::endl;
		exit(-1);
	}
	bool is_init = fclient.clientInit(argv[1], std::stoi(argv[2]));
	if (is_init == false)
	{
		LogMessage("Client init failed");
		exit(-1);
	}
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
	char buffer[] = "<activetest>ok</activetest>";
	int length = strlen(buffer);
	bool is_send = fclient.send(buffer, length);
	sleep(10);
	if (is_send == false)
		return false;
	memset(buffer, 0, strlen(buffer));
	bool is_read = fclient.read(buffer, 2, 60);
	if (is_read == false)
		return false;
	return true;
}