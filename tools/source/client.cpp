#include "public.h"
int main(int argc, char* argv[3])
{
	if (argc != 3)
	{
		std::cout << "usage: ./client <IP> <port>" << std::endl;
		exit(-1);
	}
	Client fileClient;
	fileClient.clientInit(argv[1], std::stoi(argv[2]));
}