#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <iostream>
#include <vector>
#include <string>
int main(int argc, char* argv[])
{
	if (argc < 3)
	{
		std::cout << "Usage:./procctrl <interval> <processPath> <processArgs>";
		exit(0);
	}
	for (int sig = 0; sig < 64; sig++)
	{
		signal(sig, SIG_IGN);
		close(sig);
	}
	signal(SIGCHLD, SIG_DFL);
	int pid = fork();
	if (pid > 0)
		exit(0);
	else if (pid == 0)
	{
		while (true)
		{
			int res = fork();
			if (res == 0)
			{
				execv(argv[2], argv + 2);
				exit(0);
			}
			else
			{
				wait(nullptr);
				sleep(std::stoi(argv[1]));
			}
		}
	}
	return 0;
}