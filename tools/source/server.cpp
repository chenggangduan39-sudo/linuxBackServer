#include "public.h"
#include <unistd.h>
HeartBeatMonitor hmonitor;
int main()
{
	hmonitor.registerHeart("server", 3);
	while (true)
	{
		sleep(1);
		hmonitor.beat();
		std::cout << "服务进程运行了1秒" << std::endl;
	}
	return 0;
}