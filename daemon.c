#include "daemon.h"

int daemon_init(void)
{
	pid_t pid;
	int fd0, fd1, fd2, max_fd, i;
	
	struct rlimit		r1;
	struct sigaction 	sa;
		
	//1、创建子进程
	pid = fork();
	if(pid < 0)
	{
		perror("fork failed!!!");
		exit(1);
	}
	else if(pid != 0)	//parent
	{
		exit(0);
	}

	//2、忽略SIGHUP信号(挂断信号)，防止进程因当前控制终端被关闭而被杀死
	signal(SIGHUP, SIG_IGN);
	
	
	//3、调用setsid()，让子进程运行在一个没有控制终端的新会话里面
	if(setsid() < 0)
	{
		exit(1);
	}

	//4、产生一个新的子进程，确保精灵不能打开一个终端文件来变成她的控制终端
	
	pid = fork();
	if(pid < 0)
	{
		perror("fork failed!!!");
		exit(1);
	}
	else if(pid != 0)	//parent
	{
		exit(0);
	}

	//5、让精灵进程从她的原始进程组脱离出来，防止任意发送给原始进程组的信号被传递过来
	//简言之就是把精灵进程放入新的进程组
	setpgrp();

	//6、关闭所有已经打开的文件描述符来释放父进程的资源
	max_fd = sysconf(_SC_OPEN_MAX);
	for(i=0; i<max_fd; i++)
		close(i);

	//7、清除文件权限掩码，置0
	umask(0);

	//8、更改进程的工作目录，确保它不会被卸载、导致精灵程序没了
	chdir("/");

	//初始化日志文件
	openlog("daemon_test", LOG_CONS | LOG_PID, LOG_DAEMON);

	return 0;
}
