#include "public.h"
#include <iostream>
#include <unistd.h>
int main()
{
	HeartBeatMonitor hmonter;
	hmonter.registerHeart("process_heart", 5);
	while (true)
	{
		hmonter.beat();
		sleep(1);
		std::cout << "服务进程运行了1秒" << std::endl;
	}
}