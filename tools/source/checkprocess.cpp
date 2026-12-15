#include "public.h"
#include <sys/shm.h>
#include <sys/signal.h>
#include <unistd.h>
int main()
{
	for (int i = 0; i < 64; i++)
	{
		signal(i, SIG_IGN);
		close(i);
	}
	Semaphore sema;
	int heartListID = shmget(HEARTLISTKEY, 0, 0600);
	if (heartListID == -1)
		exit(-1);
	void* shmptr = shmat(heartListID, nullptr, 0);
	HeartInfo* heart = (HeartInfo*)shmptr;
	for (int i = 0; i < 10; i++)
	{
		sema.wait();
		if (heart[i].PID == 0)
		{
			sema.signal();
			continue;
		}
		int is_alive1 = kill(heart[i].PID, 0);
		if (is_alive1 == -1)
		{
			memset(&heart[i], 0, sizeof(heart[i]));
			sema.signal();
			continue;
		}
		time_t now = time(nullptr);
		if (now - heart[i].heartbeat > heart[i].heartRate)
		{
			HeartInfo tempHeartInfo = heart[i];
			sema.signal();
			LogMessage("pid=%d,process name: %s 已超时", tempHeartInfo.PID, tempHeartInfo.name);
			kill(tempHeartInfo.PID, 15);
			bool isDead = false;
			for (int i = 0; i < 5; i++)
			{
				sleep(1);
				int is_alive2 = kill(tempHeartInfo.PID, 0);
				if (is_alive2 == -1)
				{
					isDead = true;
					break;
				}
			}
			if (isDead == false)
				kill(tempHeartInfo.PID, 9);
			continue;
		}
		sema.signal();
	}
	shmdt(shmptr);
	return 0;
}