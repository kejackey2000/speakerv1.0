/**
  @file    test.c
  @brief   This file provides code for test or debug
  @author  Application-Suzhou Team
  @version 2022-07-19, V1.0.0
  Copyright (C), 2022-2030, Anker -> Appliances(Suzhou)
**/

/* Includes ------------------------------------------------------------------*/
#include "test.h"
#include "platform.h"
#include "nr_micro_shell.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "bsp.h"
#include "test_hw.h"
#include "device_fanctrl.h"
/* Private variables ---------------------------------------------------------*/

 /**
	@func       shell_ls_cmd
	@brief      list cmd 	
	@param[in]  char argc : 参数的数目
	@param[in]  char *argv: 每个参数的起始地址和内容
	@param[out] none
	@retval     none 
**/
void shell_ls_cmd(char argc, char *argv)
{
	unsigned int i = 0;
	if (argc > 1)
	{
		if (!strcmp("cmd", &argv[argv[1]]))
		{

			for (i = 0; nr_shell.static_cmd[i].fp != NULL; i++)
			{
				shell_printf("%s",nr_shell.static_cmd[i].cmd);
				shell_printf("\r\n");
			}
		}
		else if (!strcmp("-v", &argv[argv[1]]))
		{
			shell_printf("ls version 1.0.\r\n");
		}
		else if (!strcmp("-h", &argv[argv[1]]))
		{
			shell_printf("useage: ls [options]\r\n");
			shell_printf("options: \r\n");
			shell_printf("\t -h \t: show help\r\n");
			shell_printf("\t -v \t: show version\r\n");
			shell_printf("\t cmd \t: show all commands\r\n");
		}
	}
	else
	{
		shell_printf("ls need more arguments!\r\n");
	}
}

 /**
	@func       shell_test_cmd
	@brief      list cmd 	
	@param[in]  char argc : 参数的数目
	@param[in]  char *argv: 每个参数的起始地址和内容
	@param[out] none
	@retval     none 
**/
void shell_test_cmd(char argc, char *argv)
{
	shell_printf("test command:\r\n");
	if(argc > 1)
	{
		if (!strcmp("-fanpwm", &argv[argv[1]]))
		{
			shell_printf("Fan pwm now set:%s%%\r\n",&argv[argv[2]]);
			//device_Fan_PWMSet(atoi(&argv[argv[2]]));
		}
		
	}
	else
	{
		shell_printf("test command need more arguments!\r\n");
	}
//	for (i = 0; i < argc; i++)
//	{
//		shell_printf("paras %d: %s\r\n", i, &(argv[argv[i]]));
//	}
}


#ifdef NR_SHELL_USING_EXPORT_CMD
NR_SHELL_CMD_EXPORT(ls, shell_ls_cmd);
NR_SHELL_CMD_EXPORT(test, shell_test_cmd);
#else
const static_cmd_st static_cmd[] =
	{
		{"ls", shell_ls_cmd},
		{"test", shell_test_cmd},
		{"tled",Shell_cmd_xx},
		
		{"\0", NULL}}; // do not delete this line!
#endif

		
/*--------------------------------extern -----------------------------*/

/**
	@func       Shell_BlcokProcess
	@brief      block recv char and process cmd
	@param[in]  None
	@param[out] none
	@retval     none 
**/
void  Shell_BlcokProcess(void)
{
    char c;
		c = getchar() ;  // block recv

			if(c){
			 shell(c);
			}
}
		
/**
	@func       Shell_NonblcokProcess
	@brief      nonblock recv char and process cmd
	@param[in]  Nonee
	@param[out] none
	@retval     none 
**/
void Shell_NonblcokProcess(void)
{ 
	  uint8_t* buff = NULL;
	  uint8_t  len = 0;
	  uint8_t i;
	
//	  len =  USART2_ReadRecvBuff(&buff);
	
    if( len > 0 ) // buff not empty
		{
//			USART2_ClearRecvBuff();
			
		  for(i= 0 ; i< len; i++)
			{
			   shell(buff[i]);
			}

		}
}
/**
	@func       Shell_Init
	@brief      block recv char and process cmd
	@param[in]  None
	@param[out] none
	@retval     none 
**/
void Shell_Init(void)
{
     shell_init();
}

