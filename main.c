#include "daemon.h"

int daemon_init(void);

int main(int argc, const char **argv)
{
	//创建一个精灵进程
	daemon_init();

	while(1)
	{
		syslog(LOG_DAEMON, "I am a daemon =======");
		sleep(10);
	}
	
	return 0;
}

